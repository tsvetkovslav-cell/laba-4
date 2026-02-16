#include "Form1.h"

namespace BankSystemWinForms {

    // Конструктор Form1
    Form1::Form1(void) {
        InitializeComponent();
        bank = Bank::getInstance();
        LoadSampleData();
        UpdateDataGridViews();

        // Добавляем обработчик закрытия формы
        this->FormClosing += gcnew FormClosingEventHandler(this, &Form1::Form1_FormClosing);
    }

    // Деструктор Form1
    Form1::~Form1() {
        if (components) {
            delete components;
        }
        // Принудительное завершение
        Application::Exit();
    }

    // Простой метод InputBox - версия без параметра maxLength
    String^ Form1::ShowInputBox(String^ prompt, String^ title, String^ defaultValue) {
        return ShowInputBoxWithMaxLength(prompt, title, defaultValue, 32767);
    }

    // Перегруженная версия с ограничением на количество символов
    String^ Form1::ShowInputBoxWithMaxLength(String^ prompt, String^ title, String^ defaultValue, int maxLength) {
        Form^ form = gcnew Form();
        Label^ label = gcnew Label();
        TextBox^ textBox = gcnew TextBox();
        Button^ buttonOK = gcnew Button();
        Button^ buttonCancel = gcnew Button();

        form->Text = title;
        label->Text = prompt;
        textBox->Text = defaultValue;
        textBox->MaxLength = maxLength;

        buttonOK->Text = L"OK";
        buttonOK->DialogResult = System::Windows::Forms::DialogResult::OK;
        buttonCancel->Text = L"Отмена";
        buttonCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;

        label->SetBounds(9, 20, 372, 13);
        textBox->SetBounds(12, 36, 372, 20);
        buttonOK->SetBounds(228, 72, 75, 23);
        buttonCancel->SetBounds(309, 72, 75, 23);

        form->ClientSize = System::Drawing::Size(396, 107);
        form->Controls->AddRange(gcnew array<Control^> { label, textBox, buttonOK, buttonCancel });
        form->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        form->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
        form->MinimizeBox = false;
        form->MaximizeBox = false;
        form->AcceptButton = buttonOK;
        form->CancelButton = buttonCancel;

        if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
            return textBox->Text;
        }
        return String::Empty;
    }

    // Реализация InitializeComponent
    void Form1::InitializeComponent(void) {
        this->components = gcnew System::ComponentModel::Container();
        this->Text = L"Банковская система";
        this->Size = System::Drawing::Size(800, 600);

        // Создаем TabControl
        this->tabControl1 = gcnew System::Windows::Forms::TabControl();
        this->tabControl1->Location = System::Drawing::Point(12, 12);
        this->tabControl1->Size = System::Drawing::Size(760, 400);

        // Вкладка клиентов
        this->tabPageClients = gcnew System::Windows::Forms::TabPage();
        this->tabPageClients->Text = L"Клиенты";

        // DataGridView для клиентов
        this->dataGridViewClients = gcnew System::Windows::Forms::DataGridView();
        this->dataGridViewClients->Location = System::Drawing::Point(10, 10);
        this->dataGridViewClients->Size = System::Drawing::Size(720, 300);
        this->dataGridViewClients->ReadOnly = true;
        this->dataGridViewClients->AllowUserToAddRows = false;
        this->dataGridViewClients->AllowUserToDeleteRows = false;
        this->dataGridViewClients->RowHeadersVisible = false;
        this->dataGridViewClients->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        this->dataGridViewClients->MultiSelect = false;

        // Добавляем колонки
        this->dataGridViewClients->Columns->Add("ClientName", L"Имя клиента");
        this->dataGridViewClients->Columns->Add("DepositName", L"Тип вклада");
        this->dataGridViewClients->Columns->Add("Amount", L"Сумма");
        this->dataGridViewClients->Columns->Add("Interest", L"Проценты");

        // Вкладка типов вкладов
        this->tabPageDeposits = gcnew System::Windows::Forms::TabPage();
        this->tabPageDeposits->Text = L"Типы вкладов";

        // DataGridView для типов вкладов
        this->dataGridViewDeposits = gcnew System::Windows::Forms::DataGridView();
        this->dataGridViewDeposits->Location = System::Drawing::Point(10, 10);
        this->dataGridViewDeposits->Size = System::Drawing::Size(720, 300);
        this->dataGridViewDeposits->ReadOnly = true;
        this->dataGridViewDeposits->AllowUserToAddRows = false;
        this->dataGridViewDeposits->AllowUserToDeleteRows = false;
        this->dataGridViewDeposits->RowHeadersVisible = false;
        this->dataGridViewDeposits->SelectionMode = DataGridViewSelectionMode::FullRowSelect;
        this->dataGridViewDeposits->MultiSelect = false;

        // Добавляем колонки с номером
        this->dataGridViewDeposits->Columns->Add("Number", L"№");
        this->dataGridViewDeposits->Columns->Add("DepositTypeName", L"Название");
        this->dataGridViewDeposits->Columns->Add("InterestRate", L"Ставка %");
        this->dataGridViewDeposits->Columns->Add("Category", L"Категория");

        // Делаем ширину номера
        this->dataGridViewDeposits->Columns[0]->Width = 40;

        // Добавляем DataGridView на вкладки
        this->tabPageClients->Controls->Add(this->dataGridViewClients);
        this->tabPageDeposits->Controls->Add(this->dataGridViewDeposits);

        // Добавляем вкладки в TabControl
        this->tabControl1->Controls->Add(this->tabPageClients);
        this->tabControl1->Controls->Add(this->tabPageDeposits);

        // Создаем кнопки для вкладки клиентов
        this->btnAddClient = gcnew System::Windows::Forms::Button();
        this->btnAddClient->Text = L"Добавить клиента";
        this->btnAddClient->Location = System::Drawing::Point(10, 320);
        this->btnAddClient->Size = System::Drawing::Size(120, 30);
        this->btnAddClient->Click += gcnew System::EventHandler(this, &Form1::btnAddClient_Click);

        this->btnEditClient = gcnew System::Windows::Forms::Button();
        this->btnEditClient->Text = L"Изменить клиента";
        this->btnEditClient->Location = System::Drawing::Point(140, 320);
        this->btnEditClient->Size = System::Drawing::Size(120, 30);
        this->btnEditClient->Click += gcnew System::EventHandler(this, &Form1::btnEditClient_Click);

        this->btnDeleteClient = gcnew System::Windows::Forms::Button();
        this->btnDeleteClient->Text = L"Удалить клиента";
        this->btnDeleteClient->Location = System::Drawing::Point(270, 320);
        this->btnDeleteClient->Size = System::Drawing::Size(120, 30);
        this->btnDeleteClient->Click += gcnew System::EventHandler(this, &Form1::btnDeleteClient_Click);

        this->btnOpenDeposit = gcnew System::Windows::Forms::Button();
        this->btnOpenDeposit->Text = L"Открыть вклад";
        this->btnOpenDeposit->Location = System::Drawing::Point(400, 320);
        this->btnOpenDeposit->Size = System::Drawing::Size(120, 30);
        this->btnOpenDeposit->Click += gcnew System::EventHandler(this, &Form1::btnOpenDeposit_Click);

        this->btnCalculateInterest = gcnew System::Windows::Forms::Button();
        this->btnCalculateInterest->Text = L"Рассчитать проценты";
        this->btnCalculateInterest->Location = System::Drawing::Point(530, 320);
        this->btnCalculateInterest->Size = System::Drawing::Size(120, 30);
        this->btnCalculateInterest->Click += gcnew System::EventHandler(this, &Form1::btnCalculateInterest_Click);

        // Кнопки для вкладки типов вкладов
        this->btnAddDeposit = gcnew System::Windows::Forms::Button();
        this->btnAddDeposit->Text = L"Добавить тип";
        this->btnAddDeposit->Location = System::Drawing::Point(10, 320);
        this->btnAddDeposit->Size = System::Drawing::Size(120, 30);
        this->btnAddDeposit->Click += gcnew System::EventHandler(this, &Form1::btnAddDeposit_Click);

        this->btnEditDeposit = gcnew System::Windows::Forms::Button();
        this->btnEditDeposit->Text = L"Изменить тип";
        this->btnEditDeposit->Location = System::Drawing::Point(140, 320);
        this->btnEditDeposit->Size = System::Drawing::Size(120, 30);
        this->btnEditDeposit->Click += gcnew System::EventHandler(this, &Form1::btnEditDeposit_Click);

        this->btnDeleteDeposit = gcnew System::Windows::Forms::Button();
        this->btnDeleteDeposit->Text = L"Удалить тип";
        this->btnDeleteDeposit->Location = System::Drawing::Point(270, 320);
        this->btnDeleteDeposit->Size = System::Drawing::Size(120, 30);
        this->btnDeleteDeposit->Click += gcnew System::EventHandler(this, &Form1::btnDeleteDeposit_Click);

        // Добавляем кнопки на вкладки
        this->tabPageClients->Controls->Add(this->btnAddClient);
        this->tabPageClients->Controls->Add(this->btnEditClient);
        this->tabPageClients->Controls->Add(this->btnDeleteClient);
        this->tabPageClients->Controls->Add(this->btnOpenDeposit);
        this->tabPageClients->Controls->Add(this->btnCalculateInterest);

        this->tabPageDeposits->Controls->Add(this->btnAddDeposit);
        this->tabPageDeposits->Controls->Add(this->btnEditDeposit);
        this->tabPageDeposits->Controls->Add(this->btnDeleteDeposit);

        // Создаем кнопки внизу формы
        this->btnTotalInterest = gcnew System::Windows::Forms::Button();
        this->btnTotalInterest->Text = L"Общие проценты";
        this->btnTotalInterest->Location = System::Drawing::Point(12, 420);
        this->btnTotalInterest->Size = System::Drawing::Size(120, 30);
        this->btnTotalInterest->Click += gcnew System::EventHandler(this, &Form1::btnTotalInterest_Click);

        this->btnTopPayer = gcnew System::Windows::Forms::Button();
        this->btnTopPayer->Text = L"Топ клиент";
        this->btnTopPayer->Location = System::Drawing::Point(140, 420);
        this->btnTopPayer->Size = System::Drawing::Size(120, 30);
        this->btnTopPayer->Click += gcnew System::EventHandler(this, &Form1::btnTopPayer_Click);

        this->btnSave = gcnew System::Windows::Forms::Button();
        this->btnSave->Text = L"Сохранить";
        this->btnSave->Location = System::Drawing::Point(268, 420);
        this->btnSave->Size = System::Drawing::Size(120, 30);
        this->btnSave->Click += gcnew System::EventHandler(this, &Form1::btnSave_Click);

        this->btnLoad = gcnew System::Windows::Forms::Button();
        this->btnLoad->Text = L"Загрузить";
        this->btnLoad->Location = System::Drawing::Point(396, 420);
        this->btnLoad->Size = System::Drawing::Size(120, 30);
        this->btnLoad->Click += gcnew System::EventHandler(this, &Form1::btnLoad_Click);

        this->btnSort = gcnew System::Windows::Forms::Button();
        this->btnSort->Text = L"Сортировать";
        this->btnSort->Location = System::Drawing::Point(524, 420);
        this->btnSort->Size = System::Drawing::Size(120, 30);
        this->btnSort->Click += gcnew System::EventHandler(this, &Form1::btnSort_Click);

        // Label для статуса
        this->labelStatus = gcnew System::Windows::Forms::Label();
        this->labelStatus->Text = L"Готово";
        this->labelStatus->Location = System::Drawing::Point(12, 470);
        this->labelStatus->Size = System::Drawing::Size(760, 20);
        this->labelStatus->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;

        // Добавляем все элементы на форму
        this->Controls->Add(this->tabControl1);
        this->Controls->Add(this->btnTotalInterest);
        this->Controls->Add(this->btnTopPayer);
        this->Controls->Add(this->btnSave);
        this->Controls->Add(this->btnLoad);
        this->Controls->Add(this->btnSort);
        this->Controls->Add(this->labelStatus);
    }

    // Загрузка тестовых данных
    void Form1::LoadSampleData() {
        if (bank->getDepositTypes()->Count == 0) {
            bank->addDepositType(L"Сберегательный", 5.0, DepositCategory::SAVINGS);
            bank->addDepositType(L"Накопительный", 7.5, DepositCategory::SAVINGS);
            bank->addDepositType(L"Краткосрочный", 3.0, DepositCategory::SHORT_TERM);
        }

        if (bank->getClients()->Count == 0) {
            bank->addClient(L"Иванов Иван");
            bank->addClient(L"Петров Петр");
            bank->addClient(L"Сидорова Мария");

            bank->makeDeposit(L"Иванов Иван", L"Сберегательный", 100000);
            bank->makeDeposit(L"Петров Петр", L"Накопительный", 150000);
        }
    }

    // Обновление таблицы клиентов
    void Form1::UpdateClientsGridView() {
        dataGridViewClients->Rows->Clear();
        for each(Client ^ client in bank->getClients()) {
            int index = dataGridViewClients->Rows->Add();
            dataGridViewClients->Rows[index]->Cells[0]->Value = client->firstName;

            if (client->depositType != nullptr) {
                dataGridViewClients->Rows[index]->Cells[1]->Value = client->depositType->name;
                dataGridViewClients->Rows[index]->Cells[2]->Value = client->depositAmount.ToString("F2");

                double interest = client->depositAmount * client->depositType->interestRate / 100.0;
                dataGridViewClients->Rows[index]->Cells[3]->Value = interest.ToString("F2");
            }
            else {
                dataGridViewClients->Rows[index]->Cells[1]->Value = L"Нет вклада";
                dataGridViewClients->Rows[index]->Cells[2]->Value = L"0.00";
                dataGridViewClients->Rows[index]->Cells[3]->Value = L"0.00";
            }
        }
    }

    // Обновление таблицы типов вкладов
    void Form1::UpdateDepositsGridView() {
        dataGridViewDeposits->Rows->Clear();
        int number = 1;
        for each(DepositType ^ type in bank->getDepositTypes()) {
            int index = dataGridViewDeposits->Rows->Add();
            dataGridViewDeposits->Rows[index]->Cells[0]->Value = number++.ToString();
            dataGridViewDeposits->Rows[index]->Cells[1]->Value = type->name;
            dataGridViewDeposits->Rows[index]->Cells[2]->Value = type->interestRate.ToString("F2");
            dataGridViewDeposits->Rows[index]->Cells[3]->Value = type->getCategoryString();
        }
    }

    // Обновление обеих таблиц
    void Form1::UpdateDataGridViews() {
        UpdateClientsGridView();
        UpdateDepositsGridView();
        labelStatus->Text = L"Данные обновлены: " + DateTime::Now.ToString("HH:mm:ss");
    }

    // Обработчик закрытия формы
    System::Void Form1::Form1_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
        Environment::Exit(0);
    }

    // ========== Обработчики событий ==========

    System::Void Form1::btnAddClient_Click(System::Object^ sender, System::EventArgs^ e) {
        String^ name = ShowInputBoxWithMaxLength(L"Введите имя клиента:", L"Добавление клиента", L"", 20);
        if (name != nullptr) name = name->Trim();

        if (!String::IsNullOrEmpty(name)) {
            if (name->Length <= 20) {
                if (bank->findClient(name) == nullptr) {
                    bank->addClient(name);
                    UpdateClientsGridView();
                    labelStatus->Text = L"Клиент '" + name + L"' добавлен";
                }
                else {
                    MessageBox::Show(L"Клиент с таким именем уже существует!", L"Ошибка",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
            else {
                MessageBox::Show(L"Имя клиента не должно превышать 20 символов!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }

    System::Void Form1::btnEditClient_Click(System::Object^ sender, System::EventArgs^ e) {
        if (dataGridViewClients->SelectedRows->Count > 0 && dataGridViewClients->SelectedRows[0]->Cells->Count > 0) {
            DataGridViewRow^ row = dataGridViewClients->SelectedRows[0];
            Object^ cellVal = row->Cells[0]->Value;
            if (cellVal == nullptr) return;
            String^ clientName = cellVal->ToString();

            Form2^ editForm = gcnew Form2(clientName, bank);
            if (editForm->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                String^ newName = editForm->getClientName();
                if (bank->editClient(clientName, newName)) {
                    UpdateClientsGridView();
                    labelStatus->Text = L"Клиент '" + clientName + L"' изменен на '" + newName + L"'";
                }
                else {
                    MessageBox::Show(L"Ошибка при изменении клиента!", L"Ошибка",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
            delete editForm;
        }
        else {
            MessageBox::Show(L"Выберите клиента для редактирования", L"Информация",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    System::Void Form1::btnDeleteClient_Click(System::Object^ sender, System::EventArgs^ e) {
        if (dataGridViewClients->SelectedRows->Count > 0 && dataGridViewClients->SelectedRows[0]->Cells->Count > 0) {
            DataGridViewRow^ row = dataGridViewClients->SelectedRows[0];
            Object^ cellVal = row->Cells[0]->Value;
            if (cellVal == nullptr) return;
            String^ name = cellVal->ToString();

            System::Windows::Forms::DialogResult result = MessageBox::Show(
                L"Удалить клиента '" + name + L"'?", L"Подтверждение",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question);

            if (result == System::Windows::Forms::DialogResult::Yes) {
                if (bank->removeClient(name)) {
                    UpdateClientsGridView();
                    labelStatus->Text = L"Клиент '" + name + L"' удален";
                }
            }
        }
        else {
            MessageBox::Show(L"Выберите клиента для удаления", L"Информация",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    System::Void Form1::btnAddDeposit_Click(System::Object^ sender, System::EventArgs^ e) {
        String^ name = ShowInputBoxWithMaxLength(L"Введите название вклада:", L"Добавление типа вклада", L"", 20);
        if (name != nullptr) name = name->Trim();

        if (!String::IsNullOrEmpty(name)) {
            if (name->Length <= 20) {
                if (bank->findDepositType(name) == nullptr) {
                    String^ rateStr = ShowInputBoxWithMaxLength(
                        L"Введите процентную ставку (например: 5.0 или 7.5).\nМаксимум: 1000000:",
                        L"Процентная ставка",
                        L"5.0",
                        12);

                    if (!String::IsNullOrEmpty(rateStr)) {
                        double rate;
                        rateStr = rateStr->Trim();
                        rateStr = rateStr->Replace(L",", L".");

                        int dotIndex = rateStr->IndexOf(L".");
                        if (dotIndex >= 0) {
                            rateStr = rateStr->Substring(0, dotIndex + 1) +
                                rateStr->Substring(dotIndex + 1)->Replace(L".", L"");
                        }

                        bool isValid = true;
                        int dotCount = 0;
                        for (int i = 0; i < rateStr->Length; i++) {
                            wchar_t c = rateStr[i];
                            if (c == '.') {
                                dotCount++;
                                if (dotCount > 1) {
                                    isValid = false;
                                    break;
                                }
                            }
                            else if (!Char::IsDigit(c)) {
                                isValid = false;
                                break;
                            }
                        }

                        if (isValid && rateStr->Length > 0) {
                            try {
                                rate = Double::Parse(rateStr, CultureInfo::InvariantCulture);

                                if (rate > 0 && rate <= 1000000) {
                                    String^ categoryStr = ShowInputBox(
                                        L"Выберите категорию:\n1. Краткосрочный\n2. Долгосрочный\n3. Специальный\n4. Накопительный",
                                        L"Категория вклада", L"1");

                                    int categoryIndex;
                                    if (Int32::TryParse(categoryStr, categoryIndex) &&
                                        categoryIndex >= 1 && categoryIndex <= 4) {

                                        DepositCategory cat = (DepositCategory)(categoryIndex - 1);
                                        bank->addDepositType(name, rate, cat);
                                        UpdateDepositsGridView();
                                        labelStatus->Text = L"Тип вклада '" + name + L"' добавлен";

                                        MessageBox::Show(L"Тип вклада \"" + name + L"\" добавлен с ставкой " +
                                            rate.ToString(L"F2") + L"%", L"Успешно",
                                            MessageBoxButtons::OK, MessageBoxIcon::Information);
                                    }
                                    else {
                                        MessageBox::Show(L"Ошибка: Введите только цифры и выберите номер от 1 до 4!",
                                            L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                                    }
                                }
                                else {
                                    MessageBox::Show(L"Ошибка: Процентная ставка должна быть больше 0 и не превышать 1000000!",
                                        L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                                }
                            }
                            catch (Exception^) {
                                MessageBox::Show(L"Ошибка: Введите корректную процентную ставку (например: 5.0, 7.5, 3.25)!",
                                    L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                            }
                        }
                        else {
                            MessageBox::Show(L"Ошибка: Введите корректную процентную ставку (например: 5.0, 7.5, 3.25)!",
                                L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                        }
                    }
                }
                else {
                    MessageBox::Show(L"Тип вклада с таким названием уже существует!", L"Ошибка",
                        MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
            else {
                MessageBox::Show(L"Название вклада не должно превышать 20 символов!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }

    System::Void Form1::btnEditDeposit_Click(System::Object^ sender, System::EventArgs^ e) {
        if (dataGridViewDeposits->SelectedRows->Count > 0 && dataGridViewDeposits->SelectedRows[0]->Cells->Count > 1) {
            DataGridViewRow^ row = dataGridViewDeposits->SelectedRows[0];
            Object^ cellVal = row->Cells[1]->Value;
            if (cellVal == nullptr) return;
            String^ depositTypeName = cellVal->ToString();

            DepositType^ type = bank->findDepositType(depositTypeName);
            if (type != nullptr) {
                Form2^ editForm = gcnew Form2(depositTypeName, type->interestRate, type->category, bank);
                if (editForm->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
                    String^ newName = editForm->getDepositTypeName();
                    double newRate = editForm->getDepositTypeRate();
                    DepositCategory newCategory = editForm->getDepositTypeCategory();
                    
                    if (bank->editDepositType(depositTypeName, newName, newRate, newCategory)) {
                        UpdateDepositsGridView();
                        UpdateClientsGridView();
                        labelStatus->Text = L"Тип вклада '" + depositTypeName + L"' изменен на '" + newName + L"'";
                    }
                    else {
                        MessageBox::Show(L"Ошибка при изменении типа вклада!", L"Ошибка",
                            MessageBoxButtons::OK, MessageBoxIcon::Error);
                    }
                }
                delete editForm;
            }
        }
        else {
            MessageBox::Show(L"Выберите тип вклада для редактирования", L"Информация",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    System::Void Form1::btnDeleteDeposit_Click(System::Object^ sender, System::EventArgs^ e) {
        if (dataGridViewDeposits->SelectedRows->Count > 0 && dataGridViewDeposits->SelectedRows[0]->Cells->Count > 1) {
            DataGridViewRow^ row = dataGridViewDeposits->SelectedRows[0];
            Object^ cellVal = row->Cells[1]->Value;
            if (cellVal == nullptr) return;
            String^ name = cellVal->ToString();

            System::Windows::Forms::DialogResult result = MessageBox::Show(
                L"Удалить тип вклада '" + name + L"'?", L"Подтверждение",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question);

            if (result == System::Windows::Forms::DialogResult::Yes) {
                if (bank->removeDepositType(name)) {
                    UpdateDepositsGridView();
                    UpdateClientsGridView();
                    labelStatus->Text = L"Тип вклада '" + name + L"' удален";
                }
                else {
                    MessageBox::Show(L"Нельзя удалить тип вклада, который используется клиентами!",
                        L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                }
            }
        }
        else {
            MessageBox::Show(L"Выберите тип вклада для удаления", L"Информация",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    System::Void Form1::btnOpenDeposit_Click(System::Object^ sender, System::EventArgs^ e) {
        if (dataGridViewClients->SelectedRows->Count > 0 && dataGridViewClients->SelectedRows[0]->Cells->Count > 0) {
            DataGridViewRow^ row = dataGridViewClients->SelectedRows[0];
            Object^ cellVal = row->Cells[0]->Value;
            if (cellVal == nullptr) return;
            String^ clientName = cellVal->ToString();

            auto depositTypes = bank->getDepositTypes();
            if (depositTypes->Count == 0) {
                MessageBox::Show(L"Сначала добавьте типы вкладов!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            String^ depositList = L"";
            for (int i = 0; i < depositTypes->Count; i++) {
                depositList += (i + 1).ToString() + L". " + depositTypes[i]->name +
                    L" (" + depositTypes[i]->interestRate.ToString("F1") + L"%)\n";
            }

            String^ choice = ShowInputBox(
                L"Выберите тип вклада для клиента " + clientName + L":\n" + depositList,
                L"Открытие вклада", L"1");

            int depositIndex;
            if (Int32::TryParse(choice, depositIndex) &&
                depositIndex >= 1 && depositIndex <= depositTypes->Count) {

                String^ amountStr = ShowInputBox(
                    L"Введите сумму вклада (максимум 100 000 000 000):", L"Сумма вклада", L"1000");

                if (!String::IsNullOrEmpty(amountStr)) {
                    double amount;
                    amountStr = amountStr->Replace(L",", L".");
                    if (Double::TryParse(amountStr, amount) && amount > 0) {
                        if (amount <= 100000000000) {
                            String^ depositName = depositTypes[depositIndex - 1]->name;
                            if (bank->makeDeposit(clientName, depositName, amount)) {
                                UpdateClientsGridView();
                                labelStatus->Text = L"Вклад открыт для клиента '" + clientName + L"'";
                            }
                        }
                        else {
                            MessageBox::Show(L"Ошибка: Сумма вклада не может превышать 100 000 000 000!",
                                L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                        }
                    }
                    else {
                        MessageBox::Show(L"Ошибка: Введите корректное положительное число!",
                            L"Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
                    }
                }
            }
            else {
                MessageBox::Show(L"Ошибка: Введите только цифры и выберите номер от 1 до " +
                    depositTypes->Count.ToString() + L"!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
        else {
            MessageBox::Show(L"Выберите клиента для открытия вклада", L"Информация",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    System::Void Form1::btnCalculateInterest_Click(System::Object^ sender, System::EventArgs^ e) {
        if (dataGridViewClients->SelectedRows->Count > 0 && dataGridViewClients->SelectedRows[0]->Cells->Count > 0) {
            DataGridViewRow^ row = dataGridViewClients->SelectedRows[0];
            Object^ cellVal = row->Cells[0]->Value;
            if (cellVal == nullptr) return;
            String^ clientName = cellVal->ToString();

            double interest = bank->calculateClientInterest(clientName);
            MessageBox::Show(L"Проценты по вкладу клиента '" + clientName + L"': " +
                interest.ToString("F2"), L"Расчет процентов");
        }
        else {
            MessageBox::Show(L"Выберите клиента для расчета процентов", L"Информация",
                MessageBoxButtons::OK, MessageBoxIcon::Information);
        }
    }

    System::Void Form1::btnTotalInterest_Click(System::Object^ sender, System::EventArgs^ e) {
        double total = bank->calculateTotalInterest();
        MessageBox::Show(L"Общая сумма выплат по процентам: " +
            total.ToString("F2"), L"Общий расчет");
    }

    System::Void Form1::btnTopPayer_Click(System::Object^ sender, System::EventArgs^ e) {
        Client^ topClient = bank->findTopPayer();
        if (topClient != nullptr) {
            double interest = bank->calculateClientInterest(topClient->firstName);
            MessageBox::Show(L"Клиент с максимальными процентами:\n" +
                topClient->firstName + L"\nПроценты: " + interest.ToString("F2"),
                L"Топ-клиент");
        }
        else {
            MessageBox::Show(L"Нет клиентов с открытыми вкладами", L"Информация");
        }
    }

    System::Void Form1::btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
        SaveFileDialog^ saveDialog = gcnew SaveFileDialog();
        saveDialog->Filter = L"Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
        saveDialog->Title = L"Сохранить данные";
        saveDialog->DefaultExt = L"txt";

        if (saveDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
            if (bank->saveToFile(saveDialog->FileName)) {
                labelStatus->Text = L"Данные сохранены в файл: " + saveDialog->FileName;
            }
            else {
                MessageBox::Show(L"Ошибка при сохранении файла!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }

    System::Void Form1::btnLoad_Click(System::Object^ sender, System::EventArgs^ e) {
        OpenFileDialog^ openDialog = gcnew OpenFileDialog();
        openDialog->Filter = L"Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
        openDialog->Title = L"Загрузить данные";

        if (openDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
            if (bank->loadFromFile(openDialog->FileName)) {
                UpdateDataGridViews();
                labelStatus->Text = L"Данные загружены из файла: " + openDialog->FileName;
            }
            else {
                MessageBox::Show(L"Ошибка при загрузке файла!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
        }
    }

    System::Void Form1::btnSort_Click(System::Object^ sender, System::EventArgs^ e) {
        auto clients = bank->getClients();

        for (int i = 0; i < clients->Count - 1; i++) {
            for (int j = i + 1; j < clients->Count; j++) {
                if (String::Compare(clients[i]->firstName, clients[j]->firstName) > 0) {
                    Client^ temp = clients[i];
                    clients[i] = clients[j];
                    clients[j] = temp;
                }
            }
        }

        UpdateClientsGridView();
        labelStatus->Text = L"Клиенты отсортированы по имени";
    }
}
