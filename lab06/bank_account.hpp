#pragma once
#include <cmath>
#include <stdexcept>
#include <string>
#include <utility>

class TransactionLogger {
public:
    virtual ~TransactionLogger() = default;
    virtual void record(const std::string& accountNumber, double amount) = 0;
};

class BankAccount {
    std::string accountNumber_;
    double balance_;
    TransactionLogger* logger_;

public:
    BankAccount(std::string accountNumber, double balance = 0.0,
                    TransactionLogger* logger = nullptr)
        : accountNumber_(std::move(accountNumber)), balance_(balance), logger_(logger) {
        if (!std::isfinite(balance) || balance < 0)
            throw std::invalid_argument("Invalid balance");
    }

    void deposit(double amount) {
        if (!std::isfinite(amount) || amount <= 0 || !std::isfinite(balance_ + amount))
            throw std::invalid_argument("Invalid amount");
        balance_ += amount;
        if (logger_) logger_->record(accountNumber_, amount);
    }

    void withdraw(double amount) {
        if (!std::isfinite(amount) || amount <= 0)
            throw std::invalid_argument("Invalid amount");
        if (amount > balance_)
            throw std::invalid_argument("Insufficient funds");
        balance_ -= amount;
        if (logger_) logger_->record(accountNumber_, -amount);
    }

    double getBalance() const {
        return balance_;
    }
};

