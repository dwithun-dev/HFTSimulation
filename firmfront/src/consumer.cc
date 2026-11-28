#include "./consumer.hh"

Consumer::Consumer(std::uint8_t port, Handler on_packet)
    : on_packet_{std::move(on_packet)} {
  fd_ = ::socket(AF_INET, SOCK_DGRAM, 0);
  if (fd_ < 0)
    throw std::runtime_error("socket failed");

  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  addr.sin_port = htons(port);

  if (::bind(fd_, reinterpret_cast<sockaddr *>(&addr), sizeof addr) < 0) {
    ::close(fd_);
    throw std::runtime_error("bind failed");
  }
}

Consumer::~Consumer() {
  if (fd_ >= 0)
    ::close(fd_);
}

auto Consumer::run() -> void {
  std::uint8_t buf[2048];
  while (running_) {
    ssize_t n = ::recvfrom(fd_, buf, sizeof buf, 0, nullptr, nullptr);
    if (n > 0) {
      on_packet_(buf, static_cast<std::size_t>(n));
    }
  }
}
