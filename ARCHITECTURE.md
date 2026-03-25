# Architecture Documentation / Документация по архитектуре

**[English](#architecture-overview) | [Русский](#обзор-архитектуры)**

---

## Architecture Overview

RegistryXMLExporter is a hybrid C++/CLI and native C++ application designed for high-performance Windows Registry operations with a modern managed GUI.

### Design Goals

1. **Performance**: Core registry operations use native Win32 API for maximum speed
2. **Maintainability**: Clean separation between UI (managed) and business logic (native)
3. **Extensibility**: DLL-based architecture allows easy testing and future enhancements
4. **Reliability**: Comprehensive error handling and resource management

### Technology Stack

| Layer | Technology | Purpose |
|-------|------------|---------|
| GUI | C++/CLI Windows Forms | User interface, file dialogs |
| Business Logic | Native C++ (Win32) | Registry operations, XML generation |
| System API | Windows Registry API | Low-level registry access |

---

## Component Details

### 1. RegistryExporter (GUI Layer)

**File**: `RegistryExporter/MainForm.h`, `MainForm.cpp`

**Responsibilities**:
- User interface rendering
- File dialog management
- DLL loading and function invocation
- Error message display

**Key Classes**:
```cpp
public ref class MainForm : public System::Windows::Forms::Form
{
    // Event handlers for button clicks
    void btnExport_Click(Object^ sender, EventArgs^ e);
    void btnOpenFile_Click(Object^ sender, EventArgs^ e);
    void btnSelectFile_Click(Object^ sender, EventArgs^ e);
};
```

**Design Patterns**:
- **Facade**: Simplifies complex DLL operations behind simple button clicks
- **Resource Acquisition Is Initialization (RAII)**: Proper cleanup of native resources

### 2. RegistryLib (Business Logic Layer)

**File**: `RegistryLib/dllmain.cpp`

**Exported Functions**:

```cpp
// Exports registry to XML file
extern "C" __declspec(dllexport)
int CreateF_WriteF_in_Reestr(const WCHAR* filePath);

// Reads and processes registry XML file
extern "C" __declspec(dllexport)
int ReadF(HANDLE fileHandle);
```

**Internal Functions**:

| Function | Purpose |
|----------|---------|
| `WriteOpenTag` / `WriteCloseTag` | XML tag generation |
| `ExportRegistryBranch` | Recursive registry traversal |

### 3. Data Flow

```
User Action (Click Export)
        │
        ▼
┌─────────────────┐
│  MainForm       │  btnExport_Click()
│  (C++/CLI)      │  • Validates input
└────────┬────────┘  • Loads DLL
         │
         │ LoadLibrary("RegistryLib.dll")
         │ GetProcAddress("CreateF_WriteF_in_Reestr")
         ▼
┌─────────────────┐
│  RegistryLib    │  CreateF_WriteF_in_Reestr()
│  (Native C++)   │  • Opens output file
└────────┬────────┘  • Writes XML header
         │
         │ for each root key:
         │   ExportRegistryBranch()
         ▼
┌─────────────────┐
│  Windows API    │  RegOpenKeyW()
│  (kernel32)     │  RegEnumKeyW()
└─────────────────┘  RegCloseKey()
```

---

## XML Format Specification

### Schema

```xml
<?xml version="1.0" encoding="UTF-16"?>
<REGISTRY>
    <REGISTRY_BRANCH>
        <REGISTRY_BRANCH_NAME>{HKEY_NAME}</REGISTRY_BRANCH_NAME>
        <KEY_VALUE>
            <SUBSECTION>{KEY_NAME}</SUBSECTION>
            <KEY_VALUE>
                [nested keys...]
            </KEY_VALUE>
        </KEY_VALUE>
    </REGISTRY_BRANCH>
</REGISTRY>
```

### Elements

| Element | Description |
|---------|-------------|
| `REGISTRY` | Root element containing all registry data |
| `REGISTRY_BRANCH` | Container for a root hive |
| `REGISTRY_BRANCH_NAME` | Name of the root hive |
| `KEY_VALUE` | Container for child keys (creates nesting) |
| `SUBSECTION` | Individual registry key name |

---

## Memory Management

### Resource Cleanup Strategy

```cpp
// Pattern: Acquire → Use → Release
HMODULE hLib = LoadLibrary(L"RegistryLib.dll");
if (hLib) {
    // Use library...
    FreeLibrary(hLib);  // Always release
}

// Pattern: RAII with scope
{
    HKEY hKey;
    if (RegOpenKeyW(parent, name, &hKey) == ERROR_SUCCESS) {
        // Use key...
        RegCloseKey(hKey);  // Always close
    }
}

// Pattern: Smart cleanup for heap
LPWSTR buffer = (LPWSTR)malloc(size);
if (buffer) {
    // Use buffer...
    free(buffer);  // Always free
}
```

---

## Error Handling

### Error Codes

| Return Value | Meaning |
|--------------|---------|
| 0 | Success |
| -1 | General failure |
| ERROR_INVALID_PARAMETER | Invalid input |
| ERROR_OUTOFMEMORY | Allocation failed |
| Win32 error code | System error from GetLastError() |

### Error Propagation

```
Win32 API Error
      │
      ▼
Return Error Code
      │
      ▼
Propagate to Caller
      │
      ▼
Display User Message (GUI Layer)
```

---

## Build Configuration

### Supported Platforms

| Configuration | Platform | Output |
|--------------|----------|--------|
| Debug | x86 | `Win32\Debug\` |
| Debug | x64 | `x64\Debug\` |
| Release | x86 | `Win32\Release\` |
| Release | x64 | `x64\Release\` (recommended) |

### Compiler Settings

- **C++ Standard**: C++17
- **Character Set**: Unicode
- **Runtime Library**: Multi-threaded DLL (/MD)
- **Warning Level**: W3

---

## Security Considerations

1. **Privilege Escalation**: Application requires administrator rights for complete registry access
2. **Path Validation**: Input paths should be validated before file operations
3. **Buffer Sizes**: Fixed-size buffers (CHILD_NAME_SIZE = 1024) prevent overflow
4. **Registry Protection**: Read-only operations do not modify system registry

---

## Future Enhancements

- [ ] Registry value data export (currently exports key names only)
- [ ] Asynchronous export with progress callback
- [ ] Selective branch export (GUI checkboxes)
- [ ] Registry import functionality
- [ ] XML validation against XSD schema
- [ ] Command-line interface

---

## Обзор архитектуры

RegistryXMLExporter — это гибридное приложение на C++/CLI и нативном C++, разработанное для высокопроизводительных операций с реестром Windows с современным управляемым GUI.

### Цели проектирования

1. **Производительность**: Основные операции с реестром используют нативный Win32 API
2. **Поддерживаемость**: Четкое разделение UI (управляемый) и бизнес-логики (нативная)
3. **Расширяемость**: Архитектура на основе DLL позволяет легко тестировать и улучшать
4. **Надежность**: Комплексная обработка ошибок и управление ресурсами

### Стек технологий

| Уровень | Технология | Назначение |
|---------|------------|------------|
| GUI | C++/CLI Windows Forms | Пользовательский интерфейс, диалоги файлов |
| Бизнес-логика | Нативный C++ (Win32) | Операции с реестром, генерация XML |
| Системный API | Windows Registry API | Низкоуровневый доступ к реестру |

---

## Детали компонентов

### 1. RegistryExporter (Уровень GUI)

**Файлы**: `RegistryExporter/MainForm.h`, `MainForm.cpp`

**Обязанности**:
- Отображение пользовательского интерфейса
- Управление диалогами файлов
- Загрузка DLL и вызов функций
- Отображение сообщений об ошибках

**Ключевые классы**:
```cpp
public ref class MainForm : public System::Windows::Forms::Form
{
    // Обработчики событий нажатия кнопок
    void btnExport_Click(Object^ sender, EventArgs^ e);
    void btnOpenFile_Click(Object^ sender, EventArgs^ e);
    void btnSelectFile_Click(Object^ sender, EventArgs^ e);
};
```

**Паттерны проектирования**:
- **Фасад**: Упрощает сложные операции DLL за простыми нажатиями кнопок
- **RAII**: Правильная очистка нативных ресурсов

### 2. RegistryLib (Уровень бизнес-логики)

**Файл**: `RegistryLib/dllmain.cpp`

**Экспортируемые функции**:

```cpp
// Экспортирует реестр в XML-файл
extern "C" __declspec(dllexport)
int CreateF_WriteF_in_Reestr(const WCHAR* filePath);

// Читает и обрабатывает XML-файл реестра
extern "C" __declspec(dllexport)
int ReadF(HANDLE fileHandle);
```

**Внутренние функции**:

| Функция | Назначение |
|---------|------------|
| `WriteOpenTag` / `WriteCloseTag` | Генерация XML-тегов |
| `ExportRegistryBranch` | Рекурсивный обход реестра |

### 3. Поток данных

```
Действие пользователя (Нажать Export)
              │
              ▼
┌─────────────────┐
│  MainForm       │  btnExport_Click()
│  (C++/CLI)      │  • Проверка ввода
└────────┬────────┘  • Загрузка DLL
         │
         │ LoadLibrary("RegistryLib.dll")
         │ GetProcAddress("CreateF_WriteF_in_Reestr")
         ▼
┌─────────────────┐
│  RegistryLib    │  CreateF_WriteF_in_Reestr()
│  (Native C++)   │  • Открытие файла
└────────┬────────┘  • Запись XML-заголовка
         │
         │ for each root key:
         │   ExportRegistryBranch()
         ▼
┌─────────────────┐
│  Windows API    │  RegOpenKeyW()
│  (kernel32)     │  RegEnumKeyW()
└─────────────────┘  RegCloseKey()
```

---

## Спецификация формата XML

### Схема

```xml
<?xml version="1.0" encoding="UTF-16"?>
<REGISTRY>
    <REGISTRY_BRANCH>
        <REGISTRY_BRANCH_NAME>{HKEY_NAME}</REGISTRY_BRANCH_NAME>
        <KEY_VALUE>
            <SUBSECTION>{KEY_NAME}</SUBSECTION>
            <KEY_VALUE>
                [вложенные ключи...]
            </KEY_VALUE>
        </KEY_VALUE>
    </REGISTRY_BRANCH>
</REGISTRY>
```

### Элементы

| Элемент | Описание |
|---------|----------|
| `REGISTRY` | Корневой элемент, содержащий все данные реестра |
| `REGISTRY_BRANCH` | Контейнер для корневого раздела |
| `REGISTRY_BRANCH_NAME` | Имя корневого раздела |
| `KEY_VALUE` | Контейнер для дочерних ключей (создает вложенность) |
| `SUBSECTION` | Имя отдельного ключа реестра |

---

## Управление памятью

### Стратегия очистки ресурсов

```cpp
// Паттерн: Получение → Использование → Освобождение
HMODULE hLib = LoadLibrary(L"RegistryLib.dll");
if (hLib) {
    // Использование библиотеки...
    FreeLibrary(hLib);  // Всегда освобождать
}

// Паттерн: RAII с областью видимости
{
    HKEY hKey;
    if (RegOpenKeyW(parent, name, &hKey) == ERROR_SUCCESS) {
        // Использование ключа...
        RegCloseKey(hKey);  // Всегда закрывать
    }
}

// Паттерн: Умная очистка для кучи
LPWSTR buffer = (LPWSTR)malloc(size);
if (buffer) {
    // Использование буфера...
    free(buffer);  // Всегда освобождать
}
```

---

## Обработка ошибок

### Коды ошибок

| Возвращаемое значение | Значение |
|----------------------|----------|
| 0 | Успех |
| -1 | Общая ошибка |
| ERROR_INVALID_PARAMETER | Неверный ввод |
| ERROR_OUTOFMEMORY | Ошибка выделения памяти |
| Код ошибки Win32 | Системная ошибка от GetLastError() |

### Распространение ошибок

```
Ошибка Win32 API
      │
      ▼
Возврат кода ошибки
      │
      ▼
Передача вызывающей стороне
      │
      ▼
Отображение сообщения (GUI уровень)
```

---

## Конфигурация сборки

### Поддерживаемые платформы

| Конфигурация | Платформа | Результат |
|--------------|-----------|-----------|
| Debug | x86 | `Win32\Debug\` |
| Debug | x64 | `x64\Debug\` |
| Release | x86 | `Win32\Release\` |
| Release | x64 | `x64\Release\` (рекомендуется) |

### Настройки компилятора

- **Стандарт C++**: C++17
- **Кодировка**: Unicode
- **Библиотека времени выполнения**: Multi-threaded DLL (/MD)
- **Уровень предупреждений**: W3

---

## Аспекты безопасности

1. **Повышение привилегий**: Приложение требует прав администратора для полного доступа к реестру
2. **Валидация путей**: Входные пути должны проверяться перед файловыми операциями
3. **Размеры буферов**: Буферы фиксированного размера (CHILD_NAME_SIZE = 1024) предотвращают переполнение
4. **Защита реестра**: Операции только для чтения не изменяют системный реестр

---

## Будущие улучшения

- [ ] Экспорт данных значений реестра (сейчас экспортируются только имена ключей)
- [ ] Асинхронный экспорт с callback прогресса
- [ ] Выборочный экспорт разделов (чекбоксы в GUI)
- [ ] Функциональность импорта реестра
- [ ] Валидация XML по XSD-схеме
- [ ] Интерфейс командной строки
