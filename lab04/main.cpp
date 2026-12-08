#include <iostream>
#include "strategy.hpp"
#include "chain.hpp"
#include "iterator.hpp"

int main() {
    std::cout << "STRATEGY\n";

    ChessBot bot(std::make_unique<AggressiveStrategy>());
    bot.makeMove();

    bot.setStrategy(std::make_unique<DefensiveStrategy>());
    bot.makeMove();

    bot.setStrategy(std::make_unique<PositionalStrategy>());
    bot.makeMove();

    std::cout << "\nCHAIN OF RESPONSIBILITY\n";

    BoundsHandler bounds;
    TurnHandler turn;
    KingSafetyHandler safety;

    bounds.setNext(&turn).setNext(&safety);

    if (bounds.handle({4, 3, true, true}))
        std::cout << "Move accepted\n";

    bounds.handle({9, 3, true, true});
    bounds.handle({4, 3, false, true});
    bounds.handle({4, 3, true, false});

    std::cout << "\nITERATOR\n";

    ChessBoard board;

    int count = 0;

    for (const auto& square : board) {
        std::cout << square << ' ';

        if (++count % 8 == 0)
            std::cout << '\n';
    }

    return 0;
}
