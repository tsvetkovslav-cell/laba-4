// BankClasses.cpp
#include "BankClasses.h"
using namespace System::Text;

// Реализация конструктора DepositType
DepositType::DepositType(System::String^ n, double rate, DepositCategory cat) {
    name = n;
    interestRate = rate;
    category = cat;
}

// Реализация метода getCategoryString
System::String^ DepositType::getCategoryString() {
    switch (category) {
    case DepositCategory::SHORT_TERM: return gcnew System::String(L"\u041A\u0440\u0430\u0442\u043A\u043E\u0441\u0440\u043E\u0447\u043D\u044B\u0439");
    case DepositCategory::LONG_TERM: return gcnew System::String(L"\u0414\u043E\u043B\u0433\u043E\u0441\u0440\u043E\u0447\u043D\u044B\u0439");
    case DepositCategory::SPECIAL: return gcnew System::String(L"\u0421\u043F\u0435\u0446\u0438\u0430\u043B\u044C\u043D\u044B\u0439");
    case DepositCategory::SAVINGS: return gcnew System::String(L"\u041D\u0430\u043A\u043E\u043F\u0438\u0442\u0435\u043B\u044C\u043D\u044B\u0439");
    default: return gcnew System::String(L"\u041D\u0435\u0438\u0437\u0432\u0435\u0441\u0442\u043D\u043E");
    }
}

// Реализация конструктора Client
Client::Client(System::String^ first) {
    firstName = first;
    depositAmount = 0.0;
    depositType = nullptr;
}

// Реализация конструктора Bank
Bank::Bank() {
    depositTypes = gcnew List<DepositType^>();
    clients = gcnew List<Client^>();
}

// Реализация метода getInstance
Bank^ Bank::getInstance() {
    if (instance == nullptr) {
        instance = gcnew Bank();
    }
    return instance;
}

// Реализация метода addDepositType
void Bank::addDepositType(System::String^ name, double rate, DepositCategory category) {
    if (String::IsNullOrEmpty(name) || rate <= 0 || rate > 1000000) {
        return;
    }
    depositTypes->Add(gcnew DepositType(name, rate, category));
}

// Реализация метода addClient
void Bank::addClient(System::String^ firstName) {
    clients->Add(gcnew Client(firstName));
}

// Реализация метода makeDeposit
bool Bank::makeDeposit(System::String^ clientName, System::String^ depositName, double amount) {
    Client^ client = findClient(clientName);
    DepositType^ type = findDepositType(depositName);

    if (client != nullptr && type != nullptr && amount > 0 && amount <= 100000000000) {
        client->depositAmount = amount;
        client->depositType = type;
        return true;
    }
    return false;
}

// Реализация метода calculateClientInterest
double Bank::calculateClientInterest(System::String^ clientName) {
    Client^ client = findClient(clientName);
    if (client != nullptr && client->depositType != nullptr && client->depositAmount > 0) {
        return client->depositAmount * client->depositType->interestRate / 100.0;
    }
    return 0.0;
}

// Реализация метода calculateTotalInterest
double Bank::calculateTotalInterest() {
    double total = 0.0;
    for each(Client ^ client in clients) {
        if (client->depositType != nullptr && client->depositAmount > 0) {
            total += client->depositAmount * client->depositType->interestRate / 100.0;
        }
    }
    return total;
}

// Реализация метода findTopPayer
Client^ Bank::findTopPayer() {
    Client^ topClient = nullptr;
    double maxInterest = 0.0;

    for each(Client ^ client in clients) {
        if (client->depositType != nullptr && client->depositAmount > 0) {
            double interest = client->depositAmount * client->depositType->interestRate / 100.0;
            if (interest > maxInterest) {
                maxInterest = interest;
                topClient = client;
            }
        }
    }
    return topClient;
}

// Реализация метода findClient
Client^ Bank::findClient(System::String^ name) {
    for each(Client ^ client in clients) {
        if (client->firstName->Equals(name)) {
            return client;
        }
    }
    return nullptr;
}

// Реализация метода findDepositType
DepositType^ Bank::findDepositType(System::String^ name) {
    for each(DepositType ^ type in depositTypes) {
        if (type->name->Equals(name)) {
            return type;
        }
    }
    return nullptr;
}

// Реализация метода removeClient
bool Bank::removeClient(System::String^ name) {
    for (int i = 0; i < clients->Count; i++) {
        if (clients[i]->firstName->Equals(name)) {
            clients->RemoveAt(i);
            return true;
        }
    }
    return false;
}

// Реализация метода removeDepositType
bool Bank::removeDepositType(System::String^ name) {
    // Проверяем, используется ли
    for each(Client ^ client in clients) {
        if (client->depositType != nullptr && client->depositType->name->Equals(name)) {
            return false;
        }
    }

    for (int i = 0; i < depositTypes->Count; i++) {
        if (depositTypes[i]->name->Equals(name)) {
            depositTypes->RemoveAt(i);
            return true;
        }
    }
    return false;
}

// Реализация метода getDepositTypes
List<DepositType^>^ Bank::getDepositTypes() {
    return depositTypes;
}

// Реализация метода getClients
List<Client^>^ Bank::getClients() {
    return clients;
}

// Реализация метода saveToFile
bool Bank::saveToFile(System::String^ filePath) {
    try {
        if (String::IsNullOrWhiteSpace(filePath)) return false;
        StreamWriter^ writer = gcnew StreamWriter(filePath, false, Encoding::UTF8);

        // Сохраняем типы вкладов
        writer->WriteLine("[DepositTypes]");
        for each(DepositType ^ type in depositTypes) {
            writer->WriteLine(type->name + "," +
                type->interestRate.ToString() + "," +
                ((int)type->category).ToString());
        }

        // Сохраняем клиентов
        writer->WriteLine("[Clients]");
        for each(Client ^ client in clients) {
            String^ line = client->firstName + "," +
                client->depositAmount.ToString();

            if (client->depositType != nullptr) {
                line += "," + client->depositType->name;
            }

            writer->WriteLine(line);
        }

        writer->Close();
        return true;
    }
    catch (Exception^) {
        return false;
    }
}

// Реализация метода loadFromFile
bool Bank::loadFromFile(System::String^ filePath) {
    try {
        if (String::IsNullOrWhiteSpace(filePath) || !File::Exists(filePath)) {
            return false;
        }

        StreamReader^ reader = gcnew StreamReader(filePath, Encoding::UTF8);

        depositTypes->Clear();
        clients->Clear();

        String^ line;
        String^ section = "";

        while ((line = reader->ReadLine()) != nullptr) {
            if (String::IsNullOrWhiteSpace(line)) {
                continue;
            }

            line = line->Trim();

            if (line == "[DepositTypes]") {
                section = "DepositTypes";
            }
            else if (line == "[Clients]") {
                section = "Clients";
            }
            else if (section == "DepositTypes") {
                array<String^>^ tokens = line->Split(',');
                if (tokens->Length >= 3) {
                    String^ name = tokens[0]->Trim();
                    if (String::IsNullOrEmpty(name) || name->Length > 20) continue;
                    if (findDepositType(name) != nullptr) continue;
                    double rate = 0;
                    int catNum = 0;
                    if (!Double::TryParse(tokens[1]->Trim(), rate) || rate <= 0 || rate > 1000000) continue;
                    if (!Int32::TryParse(tokens[2]->Trim(), catNum) || catNum < 0 || catNum > 3) continue;
                    addDepositType(name, rate, (DepositCategory)catNum);
                }
            }
            else if (section == "Clients") {
                array<String^>^ tokens = line->Split(',');
                if (tokens->Length >= 2) {
                    String^ name = tokens[0]->Trim();
                    if (String::IsNullOrEmpty(name) || name->Length > 20) continue;
                    if (findClient(name) != nullptr) continue;
                    double amount = 0;
                    if (!Double::TryParse(tokens[1]->Trim()->Replace(L",", L"."), amount) || amount < 0 || amount > 100000000000) continue;
                    addClient(name);
                    if (tokens->Length >= 3 && !String::IsNullOrEmpty(tokens[2]->Trim())) {
                        makeDeposit(name, tokens[2]->Trim(), amount);
                    }
                }
            }
        }

        reader->Close();
        return true;
    }
    catch (Exception^) {
        return false;
    }
}

// Реализация метода editClient
bool Bank::editClient(System::String^ oldName, System::String^ newName) {
    Client^ client = findClient(oldName);
    if (client != nullptr && !String::IsNullOrEmpty(newName)) {
        // Проверяем, что новое имя не занято другим клиентом
        if (oldName->Equals(newName) || findClient(newName) == nullptr) {
            client->firstName = newName;
            return true;
        }
    }
    return false;
}

// Реализация метода editDepositType
bool Bank::editDepositType(System::String^ oldName, System::String^ newName, double newRate, DepositCategory newCategory) {
    DepositType^ type = findDepositType(oldName);
    if (type != nullptr && !String::IsNullOrEmpty(newName) && newRate > 0 && newRate <= 1000000) {
        // Проверяем, что новое имя не занято другим типом вклада
        if (oldName->Equals(newName) || findDepositType(newName) == nullptr) {
            type->name = newName;
            type->interestRate = newRate;
            type->category = newCategory;
            return true;
        }
    }
    return false;
}
