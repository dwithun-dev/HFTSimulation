#include <cstdint>
#include <string_view>
#include <sys/socket.h>
#include <unistd.h>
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
  Server(std::string_view addr, std::uint16_t PORT)
      : addr_{addr}, PORT_{PORT} {}
  auto start() -> void;

private:
  std::string_view addr_;
  std::uint16_t PORT_;
  std::vector<ClientConnection> client_connections_;
};

} // namespace server
