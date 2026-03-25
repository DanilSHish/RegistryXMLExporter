#pragma once

#include <Windows.h>
#include <vcclr.h>

// Function pointer types for DLL functions
typedef int(WINAPI* fCreate)(const WCHAR*);
typedef int(WINAPI* fRead)(HANDLE);

namespace RegistryXMLExporter {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    /// <summary>
    /// Main form for Registry Exporter application
    /// </summary>
    public ref class MainForm : public Form
    {
    public:
        MainForm()
        {
            InitializeComponent();
        }

    protected:
        ~MainForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        Button^ btnSelectFile;
        Button^ btnExport;
        Button^ btnOpenFile;
        TextBox^ txtFilePath;
        Label^ lblFilePath;
        SaveFileDialog^ saveFileDialog;

        System::ComponentModel::IContainer^ components;

#pragma region Windows Form Designer generated code

        void InitializeComponent()
        {
            this->btnSelectFile = (gcnew Button());
            this->saveFileDialog = (gcnew SaveFileDialog());
            this->btnExport = (gcnew Button());
            this->txtFilePath = (gcnew TextBox());
            this->lblFilePath = (gcnew Label());
            this->btnOpenFile = (gcnew Button());
            this->SuspendLayout();

            // btnSelectFile
            this->btnSelectFile->Location = Drawing::Point(35, 12);
            this->btnSelectFile->Name = L"btnSelectFile";
            this->btnSelectFile->Size = Drawing::Size(195, 43);
            this->btnSelectFile->TabIndex = 0;
            this->btnSelectFile->Text = L"Select Output File";
            this->btnSelectFile->UseVisualStyleBackColor = true;
            this->btnSelectFile->Click += gcnew EventHandler(this, &MainForm::btnSelectFile_Click);

            // btnExport
            this->btnExport->Location = Drawing::Point(35, 182);
            this->btnExport->Name = L"btnExport";
            this->btnExport->Size = Drawing::Size(195, 29);
            this->btnExport->TabIndex = 1;
            this->btnExport->Text = L"Export Registry";
            this->btnExport->UseVisualStyleBackColor = true;
            this->btnExport->Click += gcnew EventHandler(this, &MainForm::btnExport_Click);

            // txtFilePath
            this->txtFilePath->Location = Drawing::Point(12, 91);
            this->txtFilePath->Name = L"txtFilePath";
            this->txtFilePath->Size = Drawing::Size(249, 20);
            this->txtFilePath->TabIndex = 2;

            // lblFilePath
            this->lblFilePath->AutoSize = true;
            this->lblFilePath->Location = Drawing::Point(62, 75);
            this->lblFilePath->Name = L"lblFilePath";
            this->lblFilePath->Size = Drawing::Size(128, 13);
            this->lblFilePath->TabIndex = 3;
            this->lblFilePath->Text = L"Output File Path:";

            // btnOpenFile
            this->btnOpenFile->Location = Drawing::Point(108, 127);
            this->btnOpenFile->Name = L"btnOpenFile";
            this->btnOpenFile->Size = Drawing::Size(75, 23);
            this->btnOpenFile->TabIndex = 4;
            this->btnOpenFile->Text = L"Browse...";
            this->btnOpenFile->UseVisualStyleBackColor = true;
            this->btnOpenFile->Click += gcnew EventHandler(this, &MainForm::btnOpenFile_Click);

            // MainForm
            this->AutoScaleDimensions = Drawing::SizeF(6, 13);
            this->AutoScaleMode = Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = Drawing::Size(273, 223);
            this->Controls->Add(this->btnOpenFile);
            this->Controls->Add(this->lblFilePath);
            this->Controls->Add(this->txtFilePath);
            this->Controls->Add(this->btnExport);
            this->Controls->Add(this->btnSelectFile);
            this->FormBorderStyle = Windows::Forms::FormBorderStyle::FixedSingle;
            this->MaximizeBox = false;
            this->Name = L"MainForm";
            this->StartPosition = Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"Registry Exporter";
            this->ResumeLayout(false);
            this->PerformLayout();
        }

#pragma endregion

        /// <summary>
        /// Exports registry to XML file
        /// </summary>
        private: System::Void btnExport_Click(Object^ sender, EventArgs^ e)
        {
            if (String::IsNullOrEmpty(txtFilePath->Text))
            {
                MessageBox::Show("Please select an output file path", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            // Load the DLL
            HMODULE hLib = LoadLibrary(L"RegistryLib.dll");
            if (!hLib)
            {
                MessageBox::Show("Failed to load RegistryLib.dll!", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            // Get function pointer
            fCreate exportRegistry = (fCreate)GetProcAddress(hLib, "CreateF_WriteF_in_Reestr");
            if (!exportRegistry)
            {
                MessageBox::Show("Export function not found!", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                FreeLibrary(hLib);
                return;
            }

            // Convert managed string to native wide string
            pin_ptr<const wchar_t> widePath = PtrToStringChars(txtFilePath->Text);

            // Call export function
            int result = exportRegistry(widePath);

            // Cleanup
            FreeLibrary(hLib);

            if (result == 0)
            {
                MessageBox::Show("Registry exported successfully!", "Success",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            else
            {
                MessageBox::Show("Failed to export registry", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        /// <summary>
        /// Opens and reads a previously exported registry file
        /// </summary>
        private: System::Void btnOpenFile_Click(Object^ sender, EventArgs^ e)
        {
            OpenFileDialog^ openDialog = gcnew OpenFileDialog();
            openDialog->Filter = "XML files (*.xml)|*.xml";

            if (openDialog->ShowDialog() != Windows::Forms::DialogResult::OK)
            {
                return;
            }

            // Load the DLL
            HMODULE hLib = LoadLibrary(L"RegistryLib.dll");
            if (!hLib)
            {
                MessageBox::Show("Failed to load RegistryLib.dll!", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            // Get read function
            fRead readRegistry = (fRead)GetProcAddress(hLib, "ReadF");
            if (!readRegistry)
            {
                MessageBox::Show("Read function not found!", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                FreeLibrary(hLib);
                return;
            }

            // Convert path
            pin_ptr<const wchar_t> widePath = PtrToStringChars(openDialog->FileName);

            // Open file for reading
            HANDLE hFile = CreateFileW(widePath, GENERIC_READ, FILE_SHARE_READ,
                NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

            if (hFile == INVALID_HANDLE_VALUE)
            {
                MessageBox::Show("Failed to open file!", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                FreeLibrary(hLib);
                return;
            }

            // Read file
            int result = readRegistry(hFile);

            // Cleanup
            CloseHandle(hFile);
            FreeLibrary(hLib);

            if (result == 0)
            {
                MessageBox::Show("File processed successfully!", "Success",
                    MessageBoxButtons::OK, MessageBoxIcon::Information);
            }
            else
            {
                MessageBox::Show("Failed to process file", "Error",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }

        /// <summary>
        /// Opens save file dialog to select output location
        /// </summary>
        private: System::Void btnSelectFile_Click(Object^ sender, EventArgs^ e)
        {
            SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
            saveDialog->Filter = "XML files (*.xml)|*.xml";
            saveDialog->DefaultExt = "xml";

            if (saveDialog->ShowDialog() == Windows::Forms::DialogResult::OK)
            {
                txtFilePath->Text = saveDialog->FileName;
            }
        }
    };
}
