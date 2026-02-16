// BankClasses.h
#pragma once

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;

// Перечисление для категорий вкладов
enum class DepositCategory {
    SHORT_TERM,   // Краткосрочный
    LONG_TERM,    // Долгосрочный
    SPECIAL,      // Специальный
    SAVINGS       // Накопительный
};

// Класс типа вклада
ref class DepositType {
public:
    System::String^ name;
    double interestRate;
    DepositCategory category;

    DepositType(System::String^ n, double rate, DepositCategory cat);
    System::String^ getCategoryString();
};

// Класс клиента
ref class Client {
public:
    System::String^ firstName;
    double depositAmount;
    DepositType^ depositType;

    Client(System::String^ first);
};

// Главный класс Банк (Singleton)
ref class Bank {
private:
    static Bank^ instance = nullptr;
    List<DepositType^>^ depositTypes;
    List<Client^>^ clients;
    Bank();

public:
    static Bank^ getInstance();
    void addDepositType(System::String^ name, double rate, DepositCategory category);
    void addClient(System::String^ firstName);
    bool makeDeposit(System::String^ clientName, System::String^ depositName, double amount);
    double calculateClientInterest(System::String^ clientName);
    double calculateTotalInterest();
    Client^ findTopPayer();
    Client^ findClient(System::String^ name);
    DepositType^ findDepositType(System::String^ name);
    bool removeClient(System::String^ name);
    bool removeDepositType(System::String^ name);
    List<DepositType^>^ getDepositTypes();
    List<Client^>^ getClients();
    bool saveToFile(System::String^ filePath);
    bool loadFromFile(System::String^ filePath);
    // Методы для редактирования
    bool editClient(System::String^ oldName, System::String^ newName);
    bool editDepositType(System::String^ oldName, System::String^ newName, double newRate, DepositCategory newCategory);
};