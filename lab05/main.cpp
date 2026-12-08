#include <iostream>
#include "proxy.hpp"
#include "bridge.hpp"
#include "adapter.hpp"

int main() {
    std::cout << "PROXY\n";

    EngineProxy proxy;

    std::cout << proxy.analyze("startpos") << '\n';
    std::cout << proxy.analyze("startpos") << '\n';
    std::cout << proxy.analyze("e2e4") << '\n';


    std::cout << "\nBRIDGE\n";

    TextRenderer text;
    UnicodeRenderer unicode;

    Pawn pawn1(text);
    Pawn pawn2(unicode);

    Knight knight1(text);
    Knight knight2(unicode);

    pawn1.draw();
    pawn2.draw();
    knight1.draw();
    knight2.draw();

    std::cout << "\nADAPTER\n";

    EngineAdapter adapter;
    MoveProvider& provider = adapter;

    std::cout << provider.getMove() << '\n';

    return 0;
}