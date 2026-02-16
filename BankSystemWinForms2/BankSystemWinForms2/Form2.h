#pragma once

#include "BankClasses.h"

namespace BankSystemWinForms {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Data;
    using namespace System::Drawing;
    using namespace System::Globalization;

    // Не главное окно: перегрузка конструктора для разных сценариев — визуальное отображение формы меняется (клиент или тип вклада).
    public ref class Form2 : public System::Windows::Forms::Form {
    public:
        Form2(String^ clientName, Bank^ bank);
        Form2(String^ depositTypeName, double rate, DepositCategory category, Bank^ bank);

    protected:
        ~Form2();

    private:
        enum class EditMode {
            Client,
            DepositType
        };

        Bank^ bank;
        EditMode editMode;
        String^ originalClientName;
        String^ originalDepositTypeName;
        double originalRate;
        DepositCategory originalCategory;

        System::Windows::Forms::Label^ label1;
        System::Windows::Forms::Label^ label2;
        System::Windows::Forms::Label^ label3;
        System::Windows::Forms::Label^ label4;
        System::Windows::Forms::TextBox^ textBox1;
        System::Windows::Forms::TextBox^ textBox2;
        System::Windows::Forms::TextBox^ textBox3;
        System::Windows::Forms::ComboBox^ comboBox1;
        System::Windows::Forms::Button^ buttonOK;
        System::Windows::Forms::Button^ buttonCancel;

        System::ComponentModel::Container^ components;

        void InitializeComponent(void);
        System::Void buttonOK_Click(System::Object^ sender, System::EventArgs^ e);

    public:
        String^ getClientName();
        String^ getDepositTypeName();
        double getDepositTypeRate();
        DepositCategory getDepositTypeCategory();
    };
}
