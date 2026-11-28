#include <cmath>
#include <cstdint>
#include <list>
#include <map>
#include <unordered_map>

enum class Side : std::uint8_t { Bid, Ask };

struct Order {
  std::uint64_t id;
  std::uint64_t user_id;
  Side side;
  std::float_t price;
  std::uint32_t quantity;
  std::uint64_t seq;
};

class OrderBook {
public:
  OrderBook();
  ~OrderBook() = default;
  auto add(Order &o) -> Order &;
  auto cancel(Order &o) -> bool;

private:
  using Level = std::list<Order>;
  struct Loc {
    Side side;
    std::float_t price;
    Level::iterator it;
  };
  std::map<std::float_t, Level, std::greater<>> bids_;
  std::map<std::float_t, Level> asks_;
  std::unordered_map<std::float_t, Loc> index_;

  template <class Book, class Crosses>
  auto match(Order &o, Book &book, Crosses crosses) {
    return;
  }
};
