#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <fstream>
#include <mutex>

class mutex {

public:

  using native_handle_type = PSRWLOCK;

  mutex() { }

  mutex(const mutex&) = delete;
  mutex& operator = (const mutex&) = delete;

  void lock() {
    AcquireSRWLockExclusive(&m_lock);
  }

  void unlock() {
    ReleaseSRWLockExclusive(&m_lock);
  }

  bool try_lock() {
    return TryAcquireSRWLockExclusive(&m_lock);
  }

  native_handle_type native_handle() {
    return &m_lock;
  }

  private:

  SRWLOCK m_lock = SRWLOCK_INIT;

};

class Log {
public:
    Log(const char* filename) : m_file(filename, std::ios::out | std::ios::trunc) {
        m_file.rdbuf()->pubsetbuf(m_buffer, sizeof(m_buffer));
    }

    template<typename... Args>
    void operator()(const Args&... args) {
        std::lock_guard lock(m_mutex);
        (m_file << ... << args) << std::endl;
    }

private:
    std::ofstream m_file;
    mutex m_mutex;
    char m_buffer[16 * 1024 * 1024];
};

inline Log logger(static_cast<const char*>("dnqol.log"));