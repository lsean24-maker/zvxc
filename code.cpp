#include "code.hpp"
#include <iostream>
using namespace std;

// ---------------------- ACCOUNT IMPLEMENTATION ----------------------

Account::Account(int acc_num, const string& acc_holder, const string& pass)
    : m_account_number(acc_num),
      m_account_holder_name(acc_holder),
      m_balance(0.0),
      m_transaction_history{},
      m_password(pass)
{
}

void Account::updateTransactions(double amount)
{
    m_balance += amount;
    m_transaction_history.push_back(amount);
}

StatusCode Account::deposit(double amount, const string& pass)
{
    if (pass != m_password)
        return StatusCode::INVALID_PASSWORD;
    if (amount <= 0)
        return StatusCode::INVALID_AMOUNT;

    updateTransactions(amount);
    return StatusCode::SUCCESS;
}

StatusCode Account::withdraw(double amount, const string& pass)
{
    if (pass != m_password)
        return StatusCode::INVALID_PASSWORD;
    if (amount <= 0)
        return StatusCode::INVALID_AMOUNT;
    if (amount > m_balance)
        return StatusCode::INSUFFICIENT_BALANCE;

    updateTransactions(-amount);
    return StatusCode::SUCCESS;
}

StatusCode Account::printBalance(const string& pass)
{
    if (pass != m_password)
        return StatusCode::INVALID_PASSWORD;

    cout << "Balance for Account Number " << m_account_number 
         << ": $" << m_balance << endl;

    return StatusCode::SUCCESS;
}

StatusCode Account::printTransactionHistory(const string& pass)
{
    if (pass != m_password)
        return StatusCode::INVALID_PASSWORD;

    cout << "Transaction History for Account Number " 
         << m_account_number << ":" << endl;

    // print from latest to oldest
    for (int i = m_transaction_history.size() - 1; i >= 0; i--)
    {
        cout << m_transaction_history[i];
        if (i > 0)
            cout << "\t";
    }
    cout << endl;

    return StatusCode::SUCCESS;
}

// ---------------------- BANK IMPLEMENTATION ----------------------

Bank::Bank()
{
    m_next_account_num = 1000;
}

bool Bank::passwordStrength(const string& pass)
{
    if (pass.length() < 7)
        return false;

    bool hasUpper = false, hasDigit = false, hasSpecial = false;

    for (char c : pass)
    {
        if (isupper(c)) hasUpper = true;
        if (isdigit(c)) hasDigit = true;
        if (c == '@' || c == '#' || c == '$' || c == '%')
            hasSpecial = true;
    }

    return hasUpper && hasDigit && hasSpecial;
}

int Bank::getLastAccountNumber()
{
    return m_next_account_num - 1;
}

StatusCode Bank::addAccount(const string& acc_holder, const string& pass)
{
    if (!passwordStrength(pass))
        return StatusCode::WEAK_PASSWORD;

    Account newAcc(m_next_account_num, acc_holder, pass);
    m_accounts.push_back(newAcc);
    m_next_account_num++;

    return StatusCode::SUCCESS;
}

StatusCode Bank::bankDeposit(int acc_num, double amount, const string& pass)
{
    for (auto& acc : m_accounts)
    {
        if (acc.getAccountNumber() == acc_num)
        {
            StatusCode status = acc.deposit(amount, pass);
            return status;
        }
    }
    return StatusCode::INVALID_ACCOUNT;
}

StatusCode Bank::bankWithdraw(int acc_num, double amount, const string& pass)
{
    for (auto& acc : m_accounts)
    {
        if (acc.getAccountNumber() == acc_num)
        {
            StatusCode status = acc.withdraw(amount, pass);
            return status;
        }
    }
    return StatusCode::INVALID_ACCOUNT;
}

StatusCode Bank::balanceInquiry(int acc_num, const string& pass)
{
    for (auto& acc : m_accounts)
    {
        if (acc.getAccountNumber() == acc_num)
        {
            StatusCode status = acc.printBalance(pass);
            return status;
        }
    }
    return StatusCode::INVALID_ACCOUNT;
}

StatusCode Bank::transactionHistory(int acc_num, const string& pass)
{
    for (auto& acc : m_accounts)
    {
        if (acc.getAccountNumber() == acc_num)
        {
            StatusCode status = acc.printTransactionHistory(pass);
            return status;
        }
    }
    return StatusCode::INVALID_ACCOUNT;
}
