#include "Form2.h"

namespace BankSystemWinForms {

    // Деструктор Form2
    Form2::~Form2() {
        if (components) {
            delete components;
        }
    }

    // Реализация InitializeComponent
    void Form2::InitializeComponent(void) {
        this->components = gcnew System::ComponentModel::Container();
        this->Text = L"Редактирование";
        this->Size = System::Drawing::Size(400, 250);
        this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
        this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
        this->MinimizeBox = false;
        this->MaximizeBox = false;

        // Label1
        this->label1 = gcnew System::Windows::Forms::Label();
        this->label1->Text = L"Поле 1:";
        this->label1->Location = System::Drawing::Point(12, 15);
        this->label1->Size = System::Drawing::Size(150, 20);
        this->Controls->Add(this->label1);

        // TextBox1
        this->textBox1 = gcnew System::Windows::Forms::TextBox();
        this->textBox1->Location = System::Drawing::Point(12, 40);
        this->textBox1->Size = System::Drawing::Size(360, 20);
        this->Controls->Add(this->textBox1);

        // Label2
        this->label2 = gcnew System::Windows::Forms::Label();
        this->label2->Text = L"Поле 2:";
        this->label2->Location = System::Drawing::Point(12, 70);
        this->label2->Size = System::Drawing::Size(150, 20);
        this->Controls->Add(this->label2);

        // TextBox2
        this->textBox2 = gcnew System::Windows::Forms::TextBox();
        this->textBox2->Location = System::Drawing::Point(12, 95);
        this->textBox2->Size = System::Drawing::Size(360, 20);
        this->Controls->Add(this->textBox2);

        // Label3
        this->label3 = gcnew System::Windows::Forms::Label();
        this->label3->Text = L"Поле 3:";
        this->label3->Location = System::Drawing::Point(12, 125);
        this->label3->Size = System::Drawing::Size(150, 20);
        this->Controls->Add(this->label3);

        // TextBox3
        this->textBox3 = gcnew System::Windows::Forms::TextBox();
        this->textBox3->Location = System::Drawing::Point(12, 150);
        this->textBox3->Size = System::Drawing::Size(360, 20);
        this->textBox3->Visible = false;
        this->Controls->Add(this->textBox3);

        // Label4
        this->label4 = gcnew System::Windows::Forms::Label();
        this->label4->Text = L"Поле 4:";
        this->label4->Location = System::Drawing::Point(12, 125);
        this->label4->Size = System::Drawing::Size(150, 20);
        this->Controls->Add(this->label4);

        // ComboBox1
        this->comboBox1 = gcnew System::Windows::Forms::ComboBox();
        this->comboBox1->Location = System::Drawing::Point(12, 150);
        this->comboBox1->Size = System::Drawing::Size(360, 21);
        this->comboBox1->DropDownStyle = ComboBoxStyle::DropDownList;
        this->Controls->Add(this->comboBox1);

        // Button OK
        this->buttonOK = gcnew System::Windows::Forms::Button();
        this->buttonOK->Text = L"OK";
        this->buttonOK->Location = System::Drawing::Point(216, 180);
        this->buttonOK->Size = System::Drawing::Size(75, 23);
        this->buttonOK->Click += gcnew System::EventHandler(this, &Form2::buttonOK_Click);
        this->Controls->Add(this->buttonOK);

        // Button Cancel
        this->buttonCancel = gcnew System::Windows::Forms::Button();
        this->buttonCancel->Text = L"Отмена";
        this->buttonCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
        this->buttonCancel->Location = System::Drawing::Point(297, 180);
        this->buttonCancel->Size = System::Drawing::Size(75, 23);
        this->Controls->Add(this->buttonCancel);

        this->AcceptButton = buttonOK;
        this->CancelButton = buttonCancel;
    }

    // Конструктор для редактирования клиента
    Form2::Form2(String^ clientName, Bank^ bank) {
        InitializeComponent();
        this->bank = bank;
        this->editMode = EditMode::Client;
        this->originalClientName = clientName;
        
        this->Text = L"Редактирование клиента";
        label1->Text = L"Имя клиента:";
        label2->Visible = false;
        textBox2->Visible = false;
        label3->Visible = false;
        textBox3->Visible = false;
        label4->Visible = false;
        comboBox1->Visible = false;
        
        textBox1->Text = clientName;
        textBox1->MaxLength = 20;
    }

    // Конструктор для редактирования типа вклада
    Form2::Form2(String^ depositTypeName, double rate, DepositCategory category, Bank^ bank) {
        InitializeComponent();
        this->bank = bank;
        this->editMode = EditMode::DepositType;
        this->originalDepositTypeName = depositTypeName;
        this->originalRate = rate;
        this->originalCategory = category;
        
        this->Text = L"Редактирование типа вклада";
        label1->Text = L"Название типа вклада:";
        label2->Text = L"Процентная ставка:";
        label3->Text = L"Категория:";
        label4->Visible = false;
        
        textBox1->Text = depositTypeName;
        textBox1->MaxLength = 20;
        textBox2->Text = rate.ToString("F2");
        textBox2->MaxLength = 12;
        
        comboBox1->Items->Add(L"1. Краткосрочный");
        comboBox1->Items->Add(L"2. Долгосрочный");
        comboBox1->Items->Add(L"3. Специальный");
        comboBox1->Items->Add(L"4. Накопительный");
        comboBox1->SelectedIndex = (int)category;
    }

    System::Void Form2::buttonOK_Click(System::Object^ sender, System::EventArgs^ e) {
        if (editMode == EditMode::Client) {
            String^ newName = textBox1->Text->Trim();
            
            if (String::IsNullOrEmpty(newName)) {
                MessageBox::Show(L"Имя клиента не может быть пустым!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            
            if (newName->Length > 20) {
                MessageBox::Show(L"Имя клиента не должно превышать 20 символов!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            
            if (!originalClientName->Equals(newName) && bank->findClient(newName) != nullptr) {
                MessageBox::Show(L"Клиент с таким именем уже существует!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
        }
        else if (editMode == EditMode::DepositType) {
            String^ newName = textBox1->Text->Trim();
            String^ rateStr = textBox2->Text->Trim();
            
            if (String::IsNullOrEmpty(newName)) {
                MessageBox::Show(L"Название типа вклада не может быть пустым!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            
            if (newName->Length > 20) {
                MessageBox::Show(L"Название типа вклада не должно превышать 20 символов!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            
            rateStr = rateStr->Replace(L",", L".");
            double rate;
            if (!Double::TryParse(rateStr, rate) || rate <= 0) {
                MessageBox::Show(L"Введите корректную процентную ставку (положительное число)!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }

            if (rate > 1000000) {
                MessageBox::Show(L"Процентная ставка не должна превышать 1000000!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            
            if (!originalDepositTypeName->Equals(newName) && bank->findDepositType(newName) != nullptr) {
                MessageBox::Show(L"Тип вклада с таким названием уже существует!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
            
            if (comboBox1->SelectedIndex < 0 || comboBox1->SelectedIndex > 3) {
                MessageBox::Show(L"Выберите категорию вклада!", L"Ошибка",
                    MessageBoxButtons::OK, MessageBoxIcon::Error);
                return;
            }
        }
        
        this->DialogResult = System::Windows::Forms::DialogResult::OK;
        this->Close();
    }

    String^ Form2::getClientName() {
        if (editMode == EditMode::Client) {
            return textBox1->Text->Trim();
        }
        return nullptr;
    }

    String^ Form2::getDepositTypeName() {
        if (editMode == EditMode::DepositType) {
            return textBox1->Text->Trim();
        }
        return nullptr;
    }

    double Form2::getDepositTypeRate() {
        if (editMode == EditMode::DepositType) {
            String^ rateStr = textBox2->Text->Trim()->Replace(L",", L".");
            double rate;
            if (Double::TryParse(rateStr, rate)) {
                return rate;
            }
        }
        return 0.0;
    }

    DepositCategory Form2::getDepositTypeCategory() {
        if (editMode == EditMode::DepositType && comboBox1->SelectedIndex >= 0) {
            return (DepositCategory)comboBox1->SelectedIndex;
        }
        return DepositCategory::SHORT_TERM;
    }
}
