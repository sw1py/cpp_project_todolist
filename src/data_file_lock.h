#ifndef TODOLIST_DATA_FILE_LOCK_H
#define TODOLIST_DATA_FILE_LOCK_H

#include <filesystem>
#include <stdexcept>
#include <system_error>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>
#endif

// Пока программа открыта, другой экземпляр не может открыть тот же список.
class DataFileLock
{
public:
    explicit DataFileLock(const std::filesystem::path& data_file)
    {
        if (data_file.has_parent_path())
        {
            std::filesystem::create_directories(data_file.parent_path());
        }
        std::filesystem::path lock_file = data_file;
        lock_file += ".lock";

#ifdef _WIN32
        handle = CreateFileW(lock_file.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                             nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (handle == INVALID_HANDLE_VALUE)
        {
            const DWORD error = GetLastError();
            if (error == ERROR_SHARING_VIOLATION)
            {
                throw std::runtime_error("ToDoList с этим списком уже открыт.");
            }
            throw std::system_error(static_cast<int>(error), std::system_category(),
                                    "Не удалось открыть файл блокировки ToDoList");
        }
#else
        handle = open(lock_file.c_str(), O_CREAT | O_RDWR | O_CLOEXEC, 0600);
        if (handle == -1)
        {
            throw std::system_error(errno, std::generic_category(),
                                    "Не удалось открыть файл блокировки ToDoList");
        }
        if (flock(handle, LOCK_EX | LOCK_NB) == -1)
        {
            const int error = errno;
            close(handle);
            if (error == EWOULDBLOCK || error == EAGAIN)
            {
                throw std::runtime_error("ToDoList с этим списком уже открыт.");
            }
            throw std::system_error(error, std::generic_category(),
                                    "Не удалось заблокировать файл ToDoList");
        }
#endif
    }

    ~DataFileLock()
    {
        // Закрытие дескриптора освобождает блокировку. Сам файл оставляем на месте.
#ifdef _WIN32
        CloseHandle(handle);
#else
        close(handle);
#endif
    }

    DataFileLock(const DataFileLock&) = delete;
    DataFileLock& operator=(const DataFileLock&) = delete;

private:
#ifdef _WIN32
    HANDLE handle;
#else
    int handle;
#endif
};

#endif
