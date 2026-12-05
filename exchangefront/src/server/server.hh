#include <arpa/inet.h>
#include <coroutine>
#include <cstdint>
#include <deque>
#include <exception>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <utility>
#include <vector>

namespace server {
/*
  @ Client Connection Object
 */
class ClientConnection {
public:
  ClientConnection(int fd) : fd_{fd} {}
  ~ClientConnection() {
    if (fd_ > 0) {
      ::close(fd_);
    }
  };

private:
  int fd_;
};

/*
  @ Server Class
  */
class Server {
public:
  Server(std::string addr, std::uint16_t PORT) : addr_{addr}, PORT_{PORT} {}
  auto start() -> void;

private:
  std::string addr_;
  std::uint16_t PORT_;
  std::vector<ClientConnection> client_connections_;
};

class worker {
public:
  worker() = default;
  ~worker() = default;

  template <typename F> auto push(F &&fn) -> void {
    tasks_.push_back(make_task(std::forward<F>(fn)));
  }

  auto run_once() -> bool {
    if (tasks_.empty()) {
      return false;
    }
    Task t = std::move(tasks_.front());
    tasks_.pop_front();
    t.resume();
    return true;
  }

  auto run_all() -> void {
    while (run_once()) {
    }
  }

private:
  struct Task {
    struct promise_type {
      Task get_return_object() noexcept {
        return Task{std::coroutine_handle<promise_type>::from_promise(*this)};
      }
      std::suspend_always initial_suspend() noexcept { return {}; }
      std::suspend_always final_suspend() noexcept { return {}; }
      void return_void() noexcept {}
      void unhandled_exception() {
        std::rethrow_exception(std::current_exception());
      }
    };

    explicit Task(std::coroutine_handle<promise_type> h) noexcept
        : handle_(h) {}
    ~Task() {
      if (handle_)
        handle_.destroy();
    }
    Task &operator=(const Task &) = delete;
    Task(Task &&other) noexcept
        : handle_(std::exchange(other.handle_, nullptr)) {}
    Task &operator=(Task &&other) noexcept {
      if (this != &other) {
        if (handle_) {
          handle_.destroy();
        }
        handle_ = std::exchange(other.handle_, nullptr);
      }
      return *this;
    }
    auto resume() -> void {
      if (handle_ && !handle_.done())
        handle_.resume();
    }

  private:
    std::coroutine_handle<promise_type> handle_ = nullptr;
  };

  template <typename F> static Task make_task(F fn) {
    fn();
    co_return;
  }

  std::deque<Task> tasks_;
};

} // namespace server
