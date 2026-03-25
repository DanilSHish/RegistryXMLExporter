# RegistryXMLExporter

**[English](#english) | [Русский](#русский)**

---

## English

A professional Windows desktop application for exporting Windows Registry data to structured XML format. The project demonstrates modern C++/CLI Windows Forms integration with native C++ DLLs for low-level system operations.

### Features

- **Complete Registry Export**: Exports all major registry hives (HKEY_CLASSES_ROOT, HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE, HKEY_USERS, HKEY_CURRENT_CONFIG)
- **Structured XML Output**: Well-formatted XML with proper nesting and hierarchy preservation
- **Modern GUI**: Clean Windows Forms interface with intuitive controls
- **Native Performance**: Core operations implemented in native C++ for maximum performance
- **Memory Safe**: Proper resource management with no memory leaks
- **Error Handling**: Comprehensive error checking and user-friendly messages

### Architecture

```
┌─────────────────────────────────────────────────────────┐
│                  RegistryXMLExporter                     │
│              (C++/CLI Windows Forms GUI)                 │
├─────────────────────────────────────────────────────────┤
│  • File selection dialogs                               │
│  • Export/Import operations                             │
│  • Progress indication                                  │
│  • Error handling UI                                    │
└─────────────────────┬───────────────────────────────────┘
                      │ LoadLibrary / GetProcAddress
                      ▼
┌─────────────────────────────────────────────────────────┐
│                   RegistryLib.dll                        │
│              (Native C++ Windows API)                    │
├─────────────────────────────────────────────────────────┤
│  • Registry traversal (RegEnumKeyW)                     │
│  • XML generation                                       │
│  • File I/O operations                                  │
└─────────────────────┬───────────────────────────────────┘
                      │
                      ▼
┌─────────────────────────────────────────────────────────┐
│              Windows Registry API                        │
│        (HKEY_* handles, RegOpenKey, etc.)               │
└─────────────────────────────────────────────────────────┘
```

See [ARCHITECTURE.md](ARCHITECTURE.md) for detailed technical documentation.

### Requirements

- Windows 7 SP1 or later (Windows 10/11 recommended)
- Visual Studio 2019 or later
- .NET Framework 4.7.2 or later
- Windows SDK 10.0 or later
- Administrator privileges (for accessing protected registry keys)

### Building from Source

```bash
# Clone the repository
git clone https://github.com/username/RegistryXMLExporter.git
cd RegistryXMLExporter

# Open solution in Visual Studio
start RegistryXMLExporter.sln
```

In Visual Studio:
1. Select configuration: `Release` | `x64` (recommended)
2. Build → Build Solution (Ctrl+Shift+B)
3. Output: `x64\Release\RegistryExporter.exe`

### Usage

1. **Run as Administrator** (required for system registry access)
2. Launch `RegistryExporter.exe`
3. Click **"Select Output File"** to choose XML destination
4. Click **"Export Registry"** to start export
5. Use **"Browse..."** to open previously exported files

### Output Format

```xml
<?xml version="1.0" encoding="UTF-16"?>
<REGISTRY>
    <REGISTRY_BRANCH>
        <REGISTRY_BRANCH_NAME>HKEY_LOCAL_MACHINE</REGISTRY_BRANCH_NAME>
        <KEY_VALUE>
            <SUBSECTION>SOFTWARE</SUBSECTION>
            <KEY_VALUE>
                <SUBSECTION>Microsoft</SUBSECTION>
                ...
            </KEY_VALUE>
        </KEY_VALUE>
    </REGISTRY_BRANCH>
</REGISTRY>
```

### Project Structure

```
RegistryXMLExporter/
├── RegistryExporter/           # GUI Application (C++/CLI)
│   ├── MainForm.h             # Main window implementation
│   ├── MainForm.cpp           # Application entry point
│   └── MainForm.resx          # UI resources
├── RegistryLib/               # Native DLL (C++)
│   ├── dllmain.cpp            # Registry export logic
│   ├── pch.h, pch.cpp         # Precompiled headers
│   └── framework.h            # Common includes
├── RegistryXMLExporter.sln    # Visual Studio solution
├── README.md                  # This file
└── ARCHITECTURE.md            # Technical documentation
```

---

## Русский

Профессиональное Windows-приложение для экспорта данных реестра Windows в структурированный XML-формат. Проект демонстрирует интеграцию современных Windows Forms на C++/CLI с нативными C++ DLL для низкоуровневых системных операций.

### Возможности

- **Полный экспорт реестра**: Экспортирует все основные разделы реестра (HKEY_CLASSES_ROOT, HKEY_CURRENT_USER, HKEY_LOCAL_MACHINE, HKEY_USERS, HKEY_CURRENT_CONFIG)
- **Структурированный XML**: Правильно отформатированный XML с сохранением иерархии
- **Современный интерфейс**: Чистый интерфейс Windows Forms с интуитивным управлением
- **Нативная производительность**: Основные операции реализованы на нативном C++ для максимальной производительности
- **Безопасность памяти**: Правильное управление ресурсами без утечек памяти
- **Обработка ошибок**: Комплексная проверка ошибок и понятные сообщения для пользователя

### Архитектура

```
┌─────────────────────────────────────────────────────────┐
│                  RegistryXMLExporter                     │
│              (C++/CLI Windows Forms GUI)                 │
├─────────────────────────────────────────────────────────┤
│  • Диалоги выбора файлов                                │
│  • Операции экспорта/импорта                            │
│  • Индикация прогресса                                  │
│  • UI обработки ошибок                                  │
└─────────────────────┬───────────────────────────────────┘
                      │ LoadLibrary / GetProcAddress
                      ▼
┌─────────────────────────────────────────────────────────┐
│                   RegistryLib.dll                        │
│              (Нативный C++ Windows API)                  │
├─────────────────────────────────────────────────────────┤
│  • Обход реестра (RegEnumKeyW)                          │
│  • Генерация XML                                        │
│  • Файловые операции                                    │
└─────────────────────┬───────────────────────────────────┘
                      │
                      ▼
┌─────────────────────────────────────────────────────────┐
│              Windows Registry API                        │
│        (HKEY_* дескрипторы, RegOpenKey и др.)           │
└─────────────────────────────────────────────────────────┘
```

Подробная техническая документация в [ARCHITECTURE_RU.md](ARCHITECTURE_RU.md).

### Требования

- Windows 7 SP1 или новее (рекомендуется Windows 10/11)
- Visual Studio 2019 или новее
- .NET Framework 4.7.2 или новее
- Windows SDK 10.0 или новее
- Права администратора (для доступа к защищенным ключам реестра)

### Сборка из исходников

```bash
# Клонировать репозиторий
git clone https://github.com/username/RegistryXMLExporter.git
cd RegistryXMLExporter

# Открыть решение в Visual Studio
start RegistryXMLExporter.sln
```

В Visual Studio:
1. Выбрать конфигурацию: `Release` | `x64` (рекомендуется)
2. Сборка → Собрать решение (Ctrl+Shift+B)
3. Результат: `x64\Release\RegistryExporter.exe`

### Использование

1. **Запустить от имени администратора** (требуется для доступа к системному реестру)
2. Запустить `RegistryExporter.exe`
3. Нажать **"Select Output File"** для выбора места сохранения XML
4. Нажать **"Export Registry"** для начала экспорта
5. Использовать **"Browse..."** для открытия ранее экспортированных файлов

### Формат вывода

```xml
<?xml version="1.0" encoding="UTF-16"?>
<REGISTRY>
    <REGISTRY_BRANCH>
        <REGISTRY_BRANCH_NAME>HKEY_LOCAL_MACHINE</REGISTRY_BRANCH_NAME>
        <KEY_VALUE>
            <SUBSECTION>SOFTWARE</SUBSECTION>
            <KEY_VALUE>
                <SUBSECTION>Microsoft</SUBSECTION>
                ...
            </KEY_VALUE>
        </KEY_VALUE>
    </REGISTRY_BRANCH>
</REGISTRY>
```

### Структура проекта

```
RegistryXMLExporter/
├── RegistryExporter/           # GUI приложение (C++/CLI)
│   ├── MainForm.h             # Реализация главного окна
│   ├── MainForm.cpp           # Точка входа приложения
│   └── MainForm.resx          # Ресурсы интерфейса
├── RegistryLib/               # Нативная DLL (C++)
│   ├── dllmain.cpp            # Логика экспорта реестра
│   ├── pch.h, pch.cpp         # Предкомпилированные заголовки
│   └── framework.h            # Общие include'ы
├── RegistryXMLExporter.sln    # Решение Visual Studio
├── README.md                  # Этот файл
└── ARCHITECTURE.md            # Техническая документация
```
