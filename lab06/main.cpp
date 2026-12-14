#include "bank_account.hpp"
#include <cassert>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <vector>

template <typename F>
void expectInvalid(F operation, const std::string& message) {
    try {
        operation();
    } catch (const std::invalid_argument& e) {
        assert(e.what() == message);
        return;
    }
    throw std::runtime_error("Expected invalid_argument");
}

class MockLogger : public TransactionLogger {
public:
    std::vector<std::pair<std::string, double>> calls;

    void record(const std::string& accountNumber, double amount) override {
        calls.emplace_back(accountNumber, amount);
    }
};

void testConstructor() {
    assert(BankAccount("001").getBalance() == 0);
    assert(BankAccount("001", 100).getBalance() == 100);
    expectInvalid([] { BankAccount("001", -1);}, "Invalid balance");
}

void testDeposit() {
    BankAccount account("001", 100);
    account.deposit(25.5);
    assert(account.getBalance() == 125.5);
    for (double amount : {0.0, -10.0}) {
        expectInvalid([&] { account.deposit(amount); }, "Invalid amount");
        assert(account.getBalance() == 125.5);
    }
}

void testWithdraw() {
    BankAccount account("001", 100);
    account.withdraw(25);
    assert(account.getBalance() == 75);
    expectInvalid([&] { account.withdraw(76); }, "Insufficient funds");
    assert(account.getBalance() == 75);
    for (double amount : {0.0, -10.0}) {
        expectInvalid([&] { account.withdraw(amount); }, "Invalid amount");
        assert(account.getBalance() == 75);
    }
    account.withdraw(75);
    assert(account.getBalance() == 0);
}

void testNonFinitAmounts() {
    BankAccount account("001", 10);
    for (double amount : {std::numeric_limits<double>::infinity(),
                          std::numeric_limits<double>::quiet_NaN()}) {
        expectInvalid([&] { BankAccount invalid("001", amount); }, "Invalid balance");
        expectInvalid([&] { account.deposit(amount); }, "Invalid amount");
        expectInvalid([&] { account.withdraw(amount); }, "Invalid amount");
        assert(account.getBalance() == 10);
    }
    BankAccount large("002", std::numeric_limits<double>::max());
    expectInvalid([&] { large.deposit(std::numeric_limits<double>::max()); }, "Invalid amount");
    assert(large.getBalance() == std::numeric_limits<double>::max());
}

void testLogger() {
    MockLogger logger;
    BankAccount account("001", 100, &logger);
    account.deposit(50);
    account.withdraw(20);
    expectInvalid([&] { account.withdraw(200); }, "Insufficient funds");
    expectInvalid([&] { account.deposit(0); }, "Invalid amount");
    expectInvalid([&] { account.withdraw(-1); }, "Invalid amount");
    assert(account.getBalance() == 130);
    assert(logger.calls.size() == 2);
    assert(logger.calls[0] == std::make_pair(std::string("001"), 50.0));
    assert(logger.calls[1] == std::make_pair(std::string("001"), -20.0));
}

int main() {
    testConstructor();
    testDeposit();
    testWithdraw();
    testNonFinitAmounts();
    testLogger();
    std::cout << "All tests passed!\n";
}