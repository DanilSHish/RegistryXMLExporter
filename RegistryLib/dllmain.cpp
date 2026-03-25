// dllmain.cpp : Defines the entry point for the DLL application.
#include "pch.h"
#include <Windows.h>
#include <string>

// Exported function declarations
extern "C" __declspec(dllexport) int CreateF_WriteF_in_Reestr(const WCHAR* filePath);
extern "C" __declspec(dllexport) int ReadF(HANDLE fileHandle);

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

// Constants
#define MAX_KEY_LENGTH 255
#define MAX_VALUE_NAME 16383
#define CHILD_NAME_SIZE 1024
#define TAB_SIZE 4

/**
 * @brief Writes an opening XML tag to file
 * @param hFile Handle to output file
 * @param tagName Name of the XML tag
 * @return 0 on success, -1 on failure
 */
int WriteOpenTag(HANDLE hFile, const WCHAR* tagName)
{
    DWORD bytesWritten;
    BOOL result = TRUE;

    result &= WriteFile(hFile, L"\n", sizeof(WCHAR), &bytesWritten, NULL);
    result &= WriteFile(hFile, L"<", sizeof(WCHAR), &bytesWritten, NULL);
    result &= WriteFile(hFile, tagName, static_cast<DWORD>(wcslen(tagName) * sizeof(WCHAR)), &bytesWritten, NULL);
    result &= WriteFile(hFile, L">", sizeof(WCHAR), &bytesWritten, NULL);

    return result ? 0 : -1;
}

/**
 * @brief Writes a closing XML tag to file
 * @param hFile Handle to output file
 * @param tagName Name of the XML tag
 * @return 0 on success, -1 on failure
 */
int WriteCloseTag(HANDLE hFile, const WCHAR* tagName)
{
    DWORD bytesWritten;
    BOOL result = TRUE;

    result &= WriteFile(hFile, L"</", 2 * sizeof(WCHAR), &bytesWritten, NULL);
    result &= WriteFile(hFile, tagName, static_cast<DWORD>(wcslen(tagName) * sizeof(WCHAR)), &bytesWritten, NULL);
    result &= WriteFile(hFile, L">", sizeof(WCHAR), &bytesWritten, NULL);

    return result ? 0 : -1;
}

/**
 * @brief Recursively exports registry keys to XML
 * @param parentKey Handle to parent registry key
 * @param indentLevel Current indentation level for formatting
 * @param hFile Handle to output file
 * @return 0 on success, error code on failure
 */
int ExportRegistryBranch(HKEY parentKey, int indentLevel, HANDLE hFile)
{
    HKEY currentKey = NULL;
    HKEY childKey = NULL;
    DWORD childIndex = 0;
    LPWSTR childName = NULL;
    LSTATUS status;

    // Allocate buffer for child key name
    childName = (LPWSTR)malloc(CHILD_NAME_SIZE * sizeof(WCHAR));
    if (!childName)
    {
        return ERROR_OUTOFMEMORY;
    }

    // Open the parent key
    status = RegOpenKeyW(parentKey, NULL, &currentKey);
    if (status != ERROR_SUCCESS)
    {
        free(childName);
        return static_cast<int>(status);
    }

    // Enumerate all child keys
    while (RegEnumKeyW(currentKey, childIndex++, childName, CHILD_NAME_SIZE) == ERROR_SUCCESS)
    {
        // Write indentation
        for (int i = 0; i < indentLevel * TAB_SIZE; ++i)
        {
            DWORD written;
            WriteFile(hFile, L" ", sizeof(WCHAR), &written, NULL);
        }

        size_t nameLen = wcslen(childName);

        // Write subsection with name
        WriteOpenTag(hFile, L"SUBSECTION");
        DWORD written;
        WriteFile(hFile, childName, static_cast<DWORD>(nameLen * sizeof(WCHAR)), &written, NULL);
        WriteCloseTag(hFile, L"SUBSECTION");

        // Recurse into child key
        WriteOpenTag(hFile, L"KEY_VALUE");

        status = RegOpenKeyW(currentKey, childName, &childKey);
        if (status == ERROR_SUCCESS)
        {
            ExportRegistryBranch(childKey, indentLevel + 1, hFile);
            RegCloseKey(childKey);
            childKey = NULL;
        }

        WriteCloseTag(hFile, L"KEY_VALUE");
    }

    // Cleanup
    if (currentKey)
    {
        RegCloseKey(currentKey);
    }
    free(childName);

    return 0;
}

/**
 * @brief Exports the entire Windows Registry to an XML file
 * @param filePath Path to output XML file
 * @return 0 on success, error code on failure
 */
int CreateF_WriteF_in_Reestr(const WCHAR* filePath)
{
    if (!filePath)
    {
        return ERROR_INVALID_PARAMETER;
    }

    // Registry root names for XML output
    const WCHAR* rootNames[] = {
        L"HKEY_CLASSES_ROOT",
        L"HKEY_CURRENT_CONFIG",
        L"HKEY_CURRENT_USER",
        L"HKEY_LOCAL_MACHINE",
        L"HKEY_USERS"
    };

    // Registry root handles
    HKEY rootKeys[] = {
        HKEY_CLASSES_ROOT,
        HKEY_CURRENT_CONFIG,
        HKEY_CURRENT_USER,
        HKEY_LOCAL_MACHINE,
        HKEY_USERS
    };

    const int numRoots = sizeof(rootKeys) / sizeof(rootKeys[0]);

    // Create output file
    HANDLE hFile = CreateFileW(
        filePath,
        GENERIC_WRITE,
        FILE_SHARE_READ,
        NULL,
        CREATE_ALWAYS,
        FILE_ATTRIBUTE_NORMAL,
        NULL);

    if (hFile == INVALID_HANDLE_VALUE)
    {
        return static_cast<int>(GetLastError());
    }

    // Write XML header
    DWORD written;
    const WCHAR* xmlHeader = L"<?xml version=\"1.0\" encoding=\"UTF-16\"?>\n<REGISTRY>";
    WriteFile(hFile, xmlHeader, static_cast<DWORD>(wcslen(xmlHeader) * sizeof(WCHAR)), &written, NULL);

    // Export each registry root
    for (int i = 0; i < numRoots; ++i)
    {
        WriteOpenTag(hFile, L"REGISTRY_BRANCH");
        WriteOpenTag(hFile, L"REGISTRY_BRANCH_NAME");

        size_t nameLen = wcslen(rootNames[i]);
        WriteFile(hFile, rootNames[i], static_cast<DWORD>(nameLen * sizeof(WCHAR)), &written, NULL);

        WriteCloseTag(hFile, L"REGISTRY_BRANCH_NAME");

        // Recursively export this branch
        ExportRegistryBranch(rootKeys[i], 1, hFile);

        WriteCloseTag(hFile, L"REGISTRY_BRANCH");
    }

    // Write XML footer
    const WCHAR* xmlFooter = L"\n</REGISTRY>";
    WriteFile(hFile, xmlFooter, static_cast<DWORD>(wcslen(xmlFooter) * sizeof(WCHAR)), &written, NULL);

    // Cleanup
    CloseHandle(hFile);

    return 0;
}

/**
 * @brief Reads and parses registry XML file (placeholder implementation)
 * @param fileHandle Handle to input file
 * @return 0 on success, error code on failure
 */
int ReadF(HANDLE fileHandle)
{
    if (fileHandle == INVALID_HANDLE_VALUE || fileHandle == NULL)
    {
        return ERROR_INVALID_PARAMETER;
    }

    // TODO: Implement proper XML parsing
    // Current implementation is a placeholder that reads the file

    WCHAR buffer;
    DWORD bytesRead;
    BOOL result;

    // Simple read loop - discards data (placeholder)
    do
    {
        result = ReadFile(fileHandle, &buffer, sizeof(WCHAR), &bytesRead, NULL);
    } while (result && bytesRead > 0);

    return 0;
}
