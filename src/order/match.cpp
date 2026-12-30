// #include <exchange_sim/order/execution_order.hpp>
// #include <exchange_sim/order/limit_order.hpp>
// #include <exchange_sim/order/market_order.hpp>
//
// #include "exchange_sim/order/order_book.hpp"
//
// namespace {
// ExecutionOrders _match_market_order_buy(OrderBook book, MarketOrder order) {
//     ExecutionOrders fills;
//
//     for (int i=0; i<book.sells.size(); i++) {
//
//     }
//
//     if (order.quantity != 0) {
//         for (int i=0; i<book.buys.size()) {
//             if book.buys[i].
//         }
//     }
//
//     return fills;
// }
//
// ExecutionOrders _match_market_order_sell(OrderBook book, MarketOrder order) {
//     ExecutionOrders fills;
//     return fills;
// }
//
// ExecutionOrders _match_limit_order_buy(OrderBook book, LimitOrder order) {
//     ExecutionOrders fills;
//     return fills;
// }
//
// ExecutionOrders _match_limit_order_sell(OrderBook book, LimitOrder order) {
//     ExecutionOrders fills;
//     return fills;
// }
// } // namespace
//
// ExecutionOrders match_market_order(OrderBook book, MarketOrder order) {
//     if (order.quantity == 0) {
//         return ExecutionOrders{};
//     }
//
//     if (order.side == Side::Buy) {
//         return _match_market_order_buy(book, order);
//     } else {
//         return _match_market_order_sell(book, order);
//     }
// };
//
// ExecutionOrders match_limit_order(OrderBook book, LimitOrder order) {
//     if (order.quantity == 0) {
//         return ExecutionOrders{};
//     }
//
//     if (order.side == Side::Buy) {
//         return _match_limit_order_buy(book, order);
//     } else {
//         return _match_limit_order_sell(book, order);
//     }
// }
