#include <QApplication>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialog>
#include <QMessageBox>
#include <QDir>
#include <QCoreApplication>
#include <QTableWidget>
#include <QHeaderView>
#include <QComboBox>
#include <QDateEdit>
#include <QDoubleSpinBox>
#include <QTextEdit>
#include <QProgressBar>
#include <QPainter>
#include <QMap>
#include <QScrollArea>
#include <QDate>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QInputDialog>

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// ================= CUSTOM MESSAGE BOX =================

void showAppMessage(QWidget *parent, QString title,
                    QString message, QMessageBox::Icon icon)
{
    QDialog popup(parent);

    popup.setWindowTitle(title);
    popup.setFixedSize(420, 230);
    popup.setStyleSheet(
        "QDialog {"
        "background-color: #FAF7F2;"
        "border: 1px solid #E8D5D5;"
        "border-radius: 15px;"
        "}"
    );

    QVBoxLayout *layout = new QVBoxLayout(&popup);
    layout->setContentsMargins(25, 22, 25, 22);
    layout->setSpacing(12);

    QLabel *iconLabel = new QLabel();

    if (icon == QMessageBox::Information)
        iconLabel->setText("✓");
    else if (icon == QMessageBox::Warning)
        iconLabel->setText("!");
    else
        iconLabel->setText("×");

    iconLabel->setAlignment(Qt::AlignCenter);
    iconLabel->setFixedSize(48, 48);

    iconLabel->setStyleSheet(
        "background-color: #DCE5D9;"
        "color: #536B55;"
        "font-size: 27px;"
        "font-weight: bold;"
        "border-radius: 24px;"
    );

    QLabel *heading = new QLabel(title);
    heading->setStyleSheet(
        "font-size: 22px;"
        "font-weight: bold;"
        "color: #704C55;"
    );

    QLabel *messageLabel = new QLabel(message);
    messageLabel->setWordWrap(true);
    messageLabel->setStyleSheet(
        "font-size: 14px;"
        "color: #59484C;"
    );

    QPushButton *okButton = new QPushButton("Continue");
    okButton->setFixedSize(120, 40);

    QHBoxLayout *iconLayout = new QHBoxLayout();
    iconLayout->addWidget(iconLabel, 0, Qt::AlignCenter);

    layout->addLayout(iconLayout);
    layout->addWidget(heading, 0, Qt::AlignCenter);
    layout->addWidget(messageLabel, 0, Qt::AlignCenter);
    layout->addStretch();
    layout->addWidget(okButton, 0, Qt::AlignCenter);

    QObject::connect(
        okButton, &QPushButton::clicked,
        &popup, &QDialog::accept
    );

    popup.exec();
}

// ================= USER CLASS =================

class User
{
private:
    string username;
    string password;

public:
    User(string u, string p)
    {
        username = u;
        password = p;
    }

    string getUsername() { return username; }
    string getPassword() { return password; }
};

// ================= INCOME RECORD =================

class Income
{
public:
    double amount;
    string category;
    string date;
    string description;

    Income()
    {
        amount = 0;
    }
};

// ================= INCOME MANAGER =================

class IncomeManager : public QDialog
{
private:

    string username;

    QTableWidget *table;
    QDoubleSpinBox *amountInput;
    QComboBox *categoryInput;
    QDateEdit *dateInput;
    QLineEdit *descriptionInput;

    // FILE PATH

    string getFilePath()
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data";

        QDir().mkpath(folder);

        return (folder + "/" +
            QString::fromStdString(username) +
            "_income.txt").toStdString();
    }

    // COUNT RECORDS

    int countRecords()
    {
        ifstream file(getFilePath());

        string line;
        int count = 0;

        while (getline(file, line))
            count++;

        file.close();

        return count;
    }

    // LOAD INCOME

    void loadIncome()
    {
        table->setRowCount(0);

        int count = countRecords();

        if (count == 0)
            return;

        // DMA

        Income *records = new Income[count];

        ifstream file(getFilePath());

        string line;
        int index = 0;

        while (getline(file, line) && index < count)
        {
            size_t p1 = line.find('|');

            if (p1 == string::npos)
                continue;

            size_t p2 = line.find('|', p1 + 1);

            if (p2 == string::npos)
                continue;

            size_t p3 = line.find('|', p2 + 1);

            if (p3 == string::npos)
                continue;

            try
            {
                records[index].amount =
                    stod(line.substr(0, p1));

                records[index].category =
                    line.substr(p1 + 1, p2 - p1 - 1);

                records[index].date =
                    line.substr(p2 + 1, p3 - p2 - 1);

                records[index].description =
                    line.substr(p3 + 1);

                index++;
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();

        // DISPLAY RECORDS

        for (int i = 0; i < index; i++)
        {
            int row = table->rowCount();

            table->insertRow(row);

            table->setItem(row, 0,
                new QTableWidgetItem(
                    QString::number(records[i].amount, 'f', 2)));

            table->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(records[i].category)));

            table->setItem(row, 2,
                new QTableWidgetItem(
                    QString::fromStdString(records[i].date)));

            table->setItem(row, 3,
                new QTableWidgetItem(
                    QString::fromStdString(records[i].description)));
        }

        // FREE MEMORY

        delete[] records;
    }

    // ADD INCOME

    void addIncome()
    {
        double amount = amountInput->value();

        string category =
            categoryInput->currentText().toStdString();

        string date =
            dateInput->date().toString("dd-MM-yyyy").toStdString();

        string description =
            descriptionInput->text().toStdString();

        // VALIDATION

        if (amount <= 0)
        {
            showAppMessage(
                this,
                "Invalid Amount",
                "Please enter an amount greater than zero.",
                QMessageBox::Warning
            );

            return;
        }

        if (description.find('|') != string::npos)
        {
            showAppMessage(
                this,
                "Invalid Description",
                "The | character is not allowed.",
                QMessageBox::Warning
            );

            return;
        }

        // SAVE RECORD

        ofstream file(getFilePath(), ios::app);

        if (!file)
        {
            showAppMessage(
                this,
                "Error",
                "Unable to save income record.",
                QMessageBox::Critical
            );

            return;
        }

        file << amount << "|"
             << category << "|"
             << date << "|"
             << description << "\n";

        file.close();

        // SUCCESS POPUP

        showAppMessage(
            this,
            "Income Added!",
            "Your income record has been saved successfully.",
            QMessageBox::Information
        );

        amountInput->setValue(0);

        descriptionInput->clear();

        // REFRESH TABLE

        loadIncome();
    }

public:

    IncomeManager(string user) : username(user)
    {
        setWindowTitle("Finance Tracker - Income Management");

        resize(1000, 720);
        setMinimumSize(850, 650);

        // WINDOW STYLING

        setStyleSheet(R"(
            QDialog {
                background-color: #FAF7F2;
            }

            QFrame#incomeCard {
                background-color: #F0E5E2;
                border-radius: 15px;
            }

            QLabel {
                color: #493B3F;
            }

            QLabel#pageTitle {
                font-size: 26px;
                font-weight: bold;
                color: #493B3F;
            }

            QLabel#subtitle {
                font-size: 13px;
                color: #806D70;
            }

            QLabel#sectionTitle {
                font-size: 18px;
                font-weight: bold;
                color: #704C55;
            }

            QLineEdit, QDoubleSpinBox, QComboBox, QDateEdit {
                background-color: #FFFFFF;
                border: 1px solid #DDC9CA;
                border-radius: 7px;
                padding: 9px;
                color: #493B3F;
                min-height: 22px;
            }

            QLineEdit:focus, QDoubleSpinBox:focus,
            QComboBox:focus, QDateEdit:focus {
                border: 2px solid #B7838D;
            }

            QPushButton {
                background-color: #A66F7B;
                color: white;
                border: none;
                border-radius: 10px;
                padding: 11px;
                font-weight: bold;
                min-height: 22px;
            }

            QPushButton:hover {
                background-color: #895966;
            }

            QTableWidget {
                background-color: white;
                alternate-background-color: #F8F1F0;
                gridline-color: #E8DADB;
                border: 1px solid #E8DADB;
                border-radius: 8px;
                color: #493B3F;
                selection-background-color: #EBD9D9;
                selection-color: #493B3F;
            }

            QHeaderView::section {
                background-color: #EBD9D9;
                color: #493B3F;
                padding: 11px;
                border: none;
                font-weight: bold;
            }
        )");

        // MAIN LAYOUT

        QVBoxLayout *mainLayout = new QVBoxLayout(this);

        mainLayout->setContentsMargins(22, 18, 22, 18);
        mainLayout->setSpacing(10);

        // HEADER

        QLabel *brand = new QLabel("FINANCE TRACKER");

        brand->setStyleSheet(
            "font-size: 12px;"
            "font-weight: bold;"
            "letter-spacing: 3px;"
            "color: #A66F7B;"
        );

        QLabel *title = new QLabel("Income Management");

        title->setObjectName("pageTitle");

        QLabel *subtitle = new QLabel(
            "Keep track of your earnings and manage your income."
        );

        subtitle->setObjectName("subtitle");

        mainLayout->addWidget(brand);
        mainLayout->addWidget(title);
        mainLayout->addWidget(subtitle);

        // INPUT CARD

        QFrame *formCard = new QFrame();

        formCard->setObjectName("incomeCard");

        QVBoxLayout *cardLayout =
            new QVBoxLayout(formCard);

        cardLayout->setContentsMargins(18, 15, 18, 15);
        cardLayout->setSpacing(9);

        QLabel *formTitle = new QLabel("Add New Income");

        formTitle->setObjectName("sectionTitle");

        cardLayout->addWidget(formTitle);

        // FORM

        QFormLayout *form = new QFormLayout();

        form->setVerticalSpacing(9);
        form->setHorizontalSpacing(15);

        amountInput = new QDoubleSpinBox();

        amountInput->setRange(0, 100000000);
        amountInput->setDecimals(2);
        amountInput->setPrefix("Rs. ");

        categoryInput = new QComboBox();

        categoryInput->addItems({
            "Salary",
            "Business",
            "Freelancing",
            "Pocket Money",
            "Investment",
            "Gift",
            "Other"
        });

        dateInput = new QDateEdit();

        dateInput->setCalendarPopup(true);
        dateInput->setDisplayFormat("dd-MM-yyyy");
        dateInput->setDate(QDate::currentDate());

        descriptionInput = new QLineEdit();

        descriptionInput->setPlaceholderText(
            "Enter income details..."
        );

        form->addRow("Amount:", amountInput);
        form->addRow("Category:", categoryInput);
        form->addRow("Date:", dateInput);
        form->addRow("Description:", descriptionInput);

        cardLayout->addLayout(form);

        // ADD BUTTON

        QPushButton *addButton =
            new QPushButton("ADD INCOME");

        addButton->setCursor(Qt::PointingHandCursor);

        cardLayout->addWidget(addButton);

        mainLayout->addWidget(formCard);

        // INCOME HISTORY

        QLabel *historyTitle =
            new QLabel("Income History");

        historyTitle->setObjectName("sectionTitle");

        mainLayout->addWidget(historyTitle);

        table = new QTableWidget();

        table->setColumnCount(4);

        table->setHorizontalHeaderLabels({
            "Amount (Rs.)",
            "Category",
            "Date",
            "Description"
        });

        table->horizontalHeader()->setSectionResizeMode(
            QHeaderView::Stretch
        );

        table->verticalHeader()->setVisible(false);

        table->setAlternatingRowColors(true);

        table->setEditTriggers(
            QAbstractItemView::NoEditTriggers
        );

        table->setSelectionBehavior(
            QAbstractItemView::SelectRows
        );

        table->setSelectionMode(
            QAbstractItemView::SingleSelection
        );

        mainLayout->addWidget(table, 1);

        // FOOTER

        QLabel *footer = new QLabel(
            "Make every rupee count."
        );

        footer->setAlignment(Qt::AlignCenter);

        footer->setStyleSheet(
            "font-size: 11px;"
            "color: #9A8588;"
        );

        mainLayout->addWidget(footer);

        // BUTTON CONNECTION

        connect(
            addButton,
            &QPushButton::clicked,
            this,
            &IncomeManager::addIncome
        );

        // LOAD DATA

        loadIncome();
    }
};
// ================= EXPENSE MANAGER =================

class ExpenseManager : public QDialog
{
private:
    string username;

    QTableWidget *table;
    QDoubleSpinBox *amountInput;
    QComboBox *categoryInput;
    QDateEdit *dateInput;
    QLineEdit *descriptionInput;

    string getFilePath()
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data";

        QDir().mkpath(folder);

        QString path =
            folder + "/" + QString::fromStdString(username)
            + "_expenses.txt";

        return path.toStdString();
    }

    void loadExpenses()
    {
        table->setRowCount(0);

        ifstream file(getFilePath());
        string line;

        while (getline(file, line))
        {
            size_t p1 = line.find('|');

            if (p1 == string::npos)
                continue;

            size_t p2 = line.find('|', p1 + 1);

            if (p2 == string::npos)
                continue;

            size_t p3 = line.find('|', p2 + 1);

            if (p3 == string::npos)
                continue;

            int row = table->rowCount();
            table->insertRow(row);

            table->setItem(row, 0,
                new QTableWidgetItem(
                    QString::fromStdString(line.substr(0, p1))));

            table->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(
                        line.substr(p1 + 1, p2 - p1 - 1))));

            table->setItem(row, 2,
                new QTableWidgetItem(
                    QString::fromStdString(
                        line.substr(p2 + 1, p3 - p2 - 1))));

            table->setItem(row, 3,
                new QTableWidgetItem(
                    QString::fromStdString(line.substr(p3 + 1))));
        }

        file.close();
    }

    void addExpense()
    {
        double amount = amountInput->value();

        string category =
            categoryInput->currentText().toStdString();

        string date =
            dateInput->date().toString("dd-MM-yyyy").toStdString();

        string description =
            descriptionInput->text().toStdString();

        if (amount <= 0)
        {
            showAppMessage(
                this,
                "Invalid Amount",
                "Enter an amount greater than zero.",
                QMessageBox::Warning
            );
            return;
        }

        if (description.find('|') != string::npos)
        {
            showAppMessage(
                this,
                "Invalid Description",
                "The | character is not allowed.",
                QMessageBox::Warning
            );
            return;
        }

        ofstream file(getFilePath(), ios::app);

        if (!file)
        {
            showAppMessage(
                this,
                "Error",
                "Unable to save expense.",
                QMessageBox::Critical
            );
            return;
        }

        file << amount << "|"
             << category << "|"
             << date << "|"
             << description << "\n";

        file.close();

        showAppMessage(
            this,
            "Expense Added!",
            "Your expense has been saved successfully.",
            QMessageBox::Information
        );

        amountInput->setValue(0);
        descriptionInput->clear();

        loadExpenses();
    }

public:

    ExpenseManager(string user) : username(user)
    {
        setWindowTitle("Finance Tracker - Expense Management");
        resize(1000, 720);
        setMinimumSize(850, 650);

        setStyleSheet(R"(
            QDialog {
                background-color: #FAF7F2;
            }

            QFrame#expenseCard {
                background-color: #F0E5E2;
                border-radius: 15px;
            }

            QLabel {
                color: #493B3F;
            }

            QLabel#pageTitle {
                font-size: 26px;
                font-weight: bold;
                color: #493B3F;
            }

            QLabel#subtitle {
                font-size: 13px;
                color: #806D70;
            }

            QLabel#sectionTitle {
                font-size: 18px;
                font-weight: bold;
                color: #704C55;
            }

            QLineEdit, QDoubleSpinBox, QComboBox, QDateEdit {
                background-color: #FFFFFF;
                border: 1px solid #DDC9CA;
                border-radius: 7px;
                padding: 9px;
                color: #493B3F;
                min-height: 22px;
            }

            QLineEdit:focus, QDoubleSpinBox:focus,
            QComboBox:focus, QDateEdit:focus {
                border: 2px solid #B7838D;
            }

            QPushButton {
                background-color: #A66F7B;
                color: white;
                border: none;
                border-radius: 10px;
                padding: 11px;
                font-weight: bold;
                min-height: 22px;
            }

            QPushButton:hover {
                background-color: #895966;
            }

            QTableWidget {
                background-color: white;
                alternate-background-color: #F8F1F0;
                gridline-color: #E8DADB;
                border: 1px solid #E8DADB;
                border-radius: 8px;
                color: #493B3F;
                selection-background-color: #EBD9D9;
                selection-color: #493B3F;
            }

            QHeaderView::section {
                background-color: #EBD9D9;
                color: #493B3F;
                padding: 11px;
                border: none;
                font-weight: bold;
            }
        )");

        QVBoxLayout *mainLayout = new QVBoxLayout(this);
        mainLayout->setContentsMargins(22, 18, 22, 18);
        mainLayout->setSpacing(10);

        QLabel *brand = new QLabel("FINANCE TRACKER");

        brand->setStyleSheet(
            "font-size: 12px;"
            "font-weight: bold;"
            "letter-spacing: 3px;"
            "color: #A66F7B;"
        );

        QLabel *title = new QLabel("Expense Management");
        title->setObjectName("pageTitle");

        QLabel *subtitle = new QLabel(
            "Record and monitor your daily expenses."
        );
        subtitle->setObjectName("subtitle");

        mainLayout->addWidget(brand);
        mainLayout->addWidget(title);
        mainLayout->addWidget(subtitle);

        // INPUT CARD

        QFrame *expenseCard = new QFrame();
        expenseCard->setObjectName("expenseCard");

        QVBoxLayout *cardLayout = new QVBoxLayout(expenseCard);
        cardLayout->setContentsMargins(18, 15, 18, 15);
        cardLayout->setSpacing(9);

        QLabel *formTitle = new QLabel("Add New Expense");
        formTitle->setObjectName("sectionTitle");

        cardLayout->addWidget(formTitle);

        QFormLayout *form = new QFormLayout();
        form->setVerticalSpacing(9);
        form->setHorizontalSpacing(15);

        amountInput = new QDoubleSpinBox();
        amountInput->setRange(0, 100000000);
        amountInput->setDecimals(2);
        amountInput->setPrefix("Rs. ");

        categoryInput = new QComboBox();

        categoryInput->addItems({
            "Food",
            "Transport",
            "Education",
            "Shopping",
            "Bills",
            "Health",
            "Entertainment",
            "Other"
        });

        dateInput = new QDateEdit();
        dateInput->setCalendarPopup(true);
        dateInput->setDisplayFormat("dd-MM-yyyy");
        dateInput->setDate(QDate::currentDate());

        descriptionInput = new QLineEdit();
        descriptionInput->setPlaceholderText(
            "Enter expense details..."
        );

        form->addRow("Amount:", amountInput);
        form->addRow("Category:", categoryInput);
        form->addRow("Date:", dateInput);
        form->addRow("Description:", descriptionInput);

        cardLayout->addLayout(form);

        QPushButton *addButton = new QPushButton("ADD EXPENSE");
        addButton->setCursor(Qt::PointingHandCursor);

        cardLayout->addWidget(addButton);

        mainLayout->addWidget(expenseCard);

        // EXPENSE HISTORY

        QLabel *historyTitle = new QLabel("Expense History");
        historyTitle->setObjectName("sectionTitle");

        mainLayout->addWidget(historyTitle);

        table = new QTableWidget();
        table->setColumnCount(4);

        table->setHorizontalHeaderLabels({
            "Amount (Rs.)",
            "Category",
            "Date",
            "Description"
        });

        table->horizontalHeader()->setSectionResizeMode(
            QHeaderView::Stretch
        );

        table->verticalHeader()->setVisible(false);
        table->setAlternatingRowColors(true);

        table->setEditTriggers(
            QAbstractItemView::NoEditTriggers
        );

        table->setSelectionBehavior(
            QAbstractItemView::SelectRows
        );

        table->setSelectionMode(
            QAbstractItemView::SingleSelection
        );

        mainLayout->addWidget(table, 1);

        connect(
            addButton,
            &QPushButton::clicked,
            this,
            &ExpenseManager::addExpense
        );

        loadExpenses();
    }
};

// ================= BUDGET MANAGER =================

class BudgetManager : public QDialog
{
private:

    string username;

    QDoubleSpinBox *budgetInput;

    QLabel *totalBudgetLabel;
    QLabel *spentLabel;
    QLabel *remainingLabel;
    QLabel *percentageLabel;

    QProgressBar *budgetProgress;

    string getBudgetPath()
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data";

        QDir().mkpath(folder);

        return (folder + "/" +
            QString::fromStdString(username) +
            "_budget.txt").toStdString();
    }

    string getExpensePath()
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data";

        return (folder + "/" +
            QString::fromStdString(username) +
            "_expenses.txt").toStdString();
    }

    double getSavedBudget()
    {
        ifstream file(getBudgetPath());

        double budget = 0;

        if (file)
            file >> budget;

        file.close();

        return budget;
    }

    double calculateMonthlyExpenses()
    {
        ifstream file(getExpensePath());

        string line;
        double total = 0;

        QDate currentDate = QDate::currentDate();

        while (getline(file, line))
        {
            size_t p1 = line.find('|');

            if (p1 == string::npos)
                continue;

            size_t p2 = line.find('|', p1 + 1);

            if (p2 == string::npos)
                continue;

            size_t p3 = line.find('|', p2 + 1);

            if (p3 == string::npos)
                continue;

            double amount = stod(line.substr(0, p1));

            string dateText =
                line.substr(p2 + 1, p3 - p2 - 1);

            QDate expenseDate = QDate::fromString(
                QString::fromStdString(dateText),
                "dd-MM-yyyy"
            );

            if (expenseDate.isValid() &&
                expenseDate.month() == currentDate.month() &&
                expenseDate.year() == currentDate.year())
            {
                total += amount;
            }
        }

        file.close();

        return total;
    }

    QFrame* createSummaryCard(
        QString heading,
        QLabel *&value,
        QString accent
    )
    {
        QFrame *card = new QFrame();

        card->setMinimumHeight(105);

        card->setStyleSheet(
            "QFrame {"
            "background-color: #F0E5E2;"
            "border: none;"
            "border-left: 5px solid " + accent + ";"
            "border-radius: 12px;"
            "}"
        );

        QVBoxLayout *cardLayout =
            new QVBoxLayout(card);

        cardLayout->setContentsMargins(14, 12, 10, 12);
        cardLayout->setSpacing(8);

        QLabel *title = new QLabel(heading);

        title->setStyleSheet(
    "QLabel {"
    "font-size: 12px;"
    "font-weight: bold;"
    "color: #806D70;"
    "background: transparent;"
    "border: none;"
    "}"
);

        value = new QLabel("Rs. 0.00");

        value->setMinimumHeight(30);

        value->setStyleSheet(
    "QLabel {"
    "font-size: 19px;"
    "font-weight: bold;"
    "color: #493B3F;"
    "background: transparent;"
    "border: none;"
    "}"
);

        cardLayout->addWidget(title);
        cardLayout->addWidget(value);

        return card;
    }

    void updateSummary()
    {
        double budget = getSavedBudget();
        double spent = calculateMonthlyExpenses();
        double remaining = budget - spent;

        totalBudgetLabel->setText(
            "Rs. " + QString::number(budget, 'f', 2)
        );

        spentLabel->setText(
            "Rs. " + QString::number(spent, 'f', 2)
        );

        remainingLabel->setText(
            "Rs. " + QString::number(remaining, 'f', 2)
        );

        double usage = 0;

        if (budget > 0)
            usage = (spent / budget) * 100;

        percentageLabel->setText(
            QString::number(usage, 'f', 1) +
            "% of budget used"
        );

        budgetProgress->setValue(
            qBound(0, static_cast<int>(usage), 100)
        );

        if (remaining < 0)
        {
            remainingLabel->setStyleSheet(
                "font-size: 19px;"
                "font-weight: bold;"
                "color: #C75B62;"
                "background: transparent;"
            );

            budgetProgress->setStyleSheet(
                "QProgressBar {"
                "background-color: #EBD9D9;"
                "border: none;"
                "border-radius: 8px;"
                "}"
                "QProgressBar::chunk {"
                "background-color: #C75B62;"
                "border-radius: 8px;"
                "}"
            );
        }
        else
        {
            remainingLabel->setStyleSheet(
                "font-size: 19px;"
                "font-weight: bold;"
                "color: #638568;"
                "background: transparent;"
            );

            budgetProgress->setStyleSheet(
                "QProgressBar {"
                "background-color: #EBD9D9;"
                "border: none;"
                "border-radius: 8px;"
                "}"
                "QProgressBar::chunk {"
                "background-color: #8BA58A;"
                "border-radius: 8px;"
                "}"
            );
        }
    }

    void saveBudget()
    {
        double budget = budgetInput->value();

        if (budget <= 0)
        {
            showAppMessage(
                this,
                "Invalid Budget",
                "Please enter a budget greater than zero.",
                QMessageBox::Warning
            );

            return;
        }

        ofstream file(getBudgetPath());

        if (!file)
        {
            showAppMessage(
                this,
                "Error",
                "Unable to save budget.",
                QMessageBox::Critical
            );

            return;
        }

        file << budget;
        file.close();

        updateSummary();

        showAppMessage(
            this,
            "Budget Saved!",
            "Your monthly budget has been updated successfully.",
            QMessageBox::Information
        );
    }

public:

    BudgetManager(string user) : username(user)
    {
        setWindowTitle("Finance Tracker - Monthly Budget");

        resize(850, 680);
        setMinimumSize(800, 620);

        QVBoxLayout *mainLayout =
            new QVBoxLayout(this);

        mainLayout->setContentsMargins(25, 20, 25, 18);
        mainLayout->setSpacing(10);

        // HEADER

        QLabel *brand =
            new QLabel("FINANCE TRACKER");

        brand->setStyleSheet(
            "font-size: 12px;"
            "font-weight: bold;"
            "letter-spacing: 3px;"
            "color: #A66F7B;"
        );

        QLabel *title =
            new QLabel("Monthly Budget Management");

        title->setStyleSheet(
            "font-size: 26px;"
            "font-weight: bold;"
            "color: #493B3F;"
        );

        QLabel *subtitle =
            new QLabel(
                "Plan your spending and stay in control of your finances."
            );

        subtitle->setStyleSheet(
            "font-size: 13px;"
            "color: #806D70;"
        );

        mainLayout->addWidget(brand);
        mainLayout->addWidget(title);
        mainLayout->addWidget(subtitle);

        // BUDGET INPUT CARD

        QFrame *inputCard = new QFrame();

        inputCard->setFixedHeight(180);

        inputCard->setStyleSheet(
            "QFrame {"
            "background-color: #F0E5E2;"
            "border: none;"
            "border-radius: 14px;"
            "}"
        );

        QVBoxLayout *inputLayout =
            new QVBoxLayout(inputCard);

        inputLayout->setContentsMargins(18, 12, 18, 12);
        inputLayout->setSpacing(7);

        QLabel *inputTitle =
            new QLabel("Set Your Monthly Budget");

        inputTitle->setStyleSheet(
            "font-size: 17px;"
            "font-weight: bold;"
            "color: #704C55;"
            "background: transparent;"
        );

        budgetInput = new QDoubleSpinBox();

        budgetInput->setRange(0, 100000000);
        budgetInput->setDecimals(2);
        budgetInput->setPrefix("Rs. ");
        budgetInput->setValue(getSavedBudget());
        budgetInput->setMinimumHeight(36);

        QPushButton *saveButton =
            new QPushButton("SAVE MONTHLY BUDGET");

        saveButton->setFixedHeight(38);

        saveButton->setStyleSheet(
            "QPushButton {"
            "background-color: #A66F7B;"
            "color: white;"
            "font-size: 13px;"
            "font-weight: bold;"
            "border: none;"
            "border-radius: 13px;"
            "}"
            "QPushButton:hover {"
            "background-color: #895966;"
            "}"
        );

        inputLayout->addWidget(inputTitle);
        inputLayout->addWidget(budgetInput);
        inputLayout->addWidget(saveButton);

        mainLayout->addWidget(inputCard);

        // SUMMARY HEADING

        QLabel *summaryTitle =
            new QLabel("Your Monthly Overview");

        summaryTitle->setStyleSheet(
            "font-size: 20px;"
            "font-weight: bold;"
            "color: #704C55;"
        );

        mainLayout->addWidget(summaryTitle);

        // THREE SUMMARY CARDS

        QHBoxLayout *summaryLayout =
            new QHBoxLayout();

        summaryLayout->setSpacing(12);

        summaryLayout->addWidget(
            createSummaryCard(
                "MONTHLY BUDGET",
                totalBudgetLabel,
                "#A66F7B"
            )
        );

        summaryLayout->addWidget(
            createSummaryCard(
                "TOTAL EXPENSES",
                spentLabel,
                "#C77D86"
            )
        );

        summaryLayout->addWidget(
            createSummaryCard(
                "REMAINING BUDGET",
                remainingLabel,
                "#8BA58A"
            )
        );

        mainLayout->addLayout(summaryLayout);

        // BUDGET USAGE CARD

        QFrame *progressCard = new QFrame();

        progressCard->setFixedHeight(115);

        progressCard->setStyleSheet(
            "QFrame {"
            "background-color: #F0E5E2;"
            "border: none;"
            "border-radius: 14px;"
            "}"
        );

        QVBoxLayout *progressLayout =
            new QVBoxLayout(progressCard);

        progressLayout->setContentsMargins(18, 12, 18, 12);
        progressLayout->setSpacing(8);

        QLabel *progressTitle =
            new QLabel("Budget Usage");

        progressTitle->setStyleSheet(
            "font-size: 16px;"
            "font-weight: bold;"
            "color: #704C55;"
            "background: transparent;"
        );

        percentageLabel = new QLabel();

        percentageLabel->setStyleSheet(
            "font-size: 13px;"
            "font-weight: bold;"
            "color: #806D70;"
            "background: transparent;"
        );

        budgetProgress = new QProgressBar();

        budgetProgress->setRange(0, 100);
        budgetProgress->setTextVisible(false);
        budgetProgress->setFixedHeight(15);

        progressLayout->addWidget(progressTitle);
        progressLayout->addWidget(percentageLabel);
        progressLayout->addWidget(budgetProgress);

        mainLayout->addWidget(progressCard);

        // FOOTER

        QLabel *footer =
            new QLabel("Spend wisely. Save consistently.");

        footer->setAlignment(Qt::AlignCenter);

        footer->setStyleSheet(
            "font-size: 11px;"
            "color: #9A8588;"
        );

        mainLayout->addStretch();
        mainLayout->addWidget(footer);

        // CONNECTIONS

        connect(
            saveButton,
            &QPushButton::clicked,
            this,
            &BudgetManager::saveBudget
        );

        updateSummary();
    }
};

// ================= TRANSACTION HISTORY =================

class TransactionHistory : public QDialog
{
private:
    string username;

    QTableWidget *table;
    QLineEdit *searchBox;
    QComboBox *typeFilter;
    QComboBox *categoryFilter;

    string getFilePath(string type)
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data/";

        QString fileName = QString::fromStdString(username);

        if (type == "Income")
            fileName += "_income.txt";
        else
            fileName += "_expenses.txt";

        return (folder + fileName).toStdString();
    }

    void loadFile(string filePath, string type)
    {
        ifstream file(filePath);

        if (!file.is_open())
            return;

        string line;

        while (getline(file, line))
        {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (p1 == string::npos ||
                p2 == string::npos ||
                p3 == string::npos)
                continue;

            int row = table->rowCount();
            table->insertRow(row);

            table->setItem(row, 0,
                new QTableWidgetItem(QString::fromStdString(type)));

            table->setItem(row, 1,
                new QTableWidgetItem(
                    QString::fromStdString(line.substr(0, p1))));

            string category =
                line.substr(p1 + 1, p2 - p1 - 1);

            table->setItem(row, 2,
                new QTableWidgetItem(
                    QString::fromStdString(category)));

            table->setItem(row, 3,
                new QTableWidgetItem(
                    QString::fromStdString(
                        line.substr(p2 + 1, p3 - p2 - 1))));

            table->setItem(row, 4,
                new QTableWidgetItem(
                    QString::fromStdString(line.substr(p3 + 1))));

            // Hidden columns

            table->setItem(row, 5,
                new QTableWidgetItem(
                    QString::fromStdString(filePath)));

            table->setItem(row, 6,
                new QTableWidgetItem(
                    QString::fromStdString(line)));

            if (categoryFilter->findText(
                    QString::fromStdString(category)) == -1)
            {
                categoryFilter->addItem(
                    QString::fromStdString(category));
            }
        }

        file.close();
    }

    void loadTransactions()
    {
        table->setSortingEnabled(false);
        table->setRowCount(0);

        categoryFilter->clear();
        categoryFilter->addItem("All Categories");

        loadFile(getFilePath("Income"), "Income");
        loadFile(getFilePath("Expense"), "Expense");

        table->setSortingEnabled(true);

        applyFilters();
    }

    void applyFilters()
    {
        QString search = searchBox->text().toLower();

        QString selectedType = typeFilter->currentText();

        QString selectedCategory =
            categoryFilter->currentText();

        for (int row = 0; row < table->rowCount(); row++)
        {
            QString type = table->item(row, 0)->text();
            QString amount = table->item(row, 1)->text();
            QString category = table->item(row, 2)->text();
            QString date = table->item(row, 3)->text();
            QString description = table->item(row, 4)->text();

            QString combined =
                type + " " + amount + " " +
                category + " " + date + " " + description;

            bool matchesSearch =
                combined.toLower().contains(search);

            bool matchesType =
                (selectedType == "All" ||
                 type == selectedType);

            bool matchesCategory =
                (selectedCategory == "All Categories" ||
                 category == selectedCategory);

            table->setRowHidden(
                row,
                !(matchesSearch &&
                  matchesType &&
                  matchesCategory)
            );
        }
    }

    bool updateFile(
        string filePath,
        string oldRecord,
        string newRecord,
        bool deleteRecord)
    {
        ifstream file(filePath);

        if (!file.is_open())
            return false;

        int count = 0;
        string line;

        while (getline(file, line))
            count++;

        file.close();

        // DMA

        string *records = new string[count];

        ifstream input(filePath);

        if (!input.is_open())
        {
            delete[] records;
            return false;
        }

        int index = 0;

        while (getline(input, line) && index < count)
        {
            records[index] = line;
            index++;
        }

        input.close();

        int foundIndex = -1;

        for (int i = 0; i < index; i++)
        {
            if (records[i] == oldRecord)
            {
                foundIndex = i;
                break;
            }
        }

        if (foundIndex == -1)
        {
            delete[] records;
            return false;
        }

        if (!deleteRecord)
            records[foundIndex] = newRecord;

        ofstream output(filePath, ios::trunc);

        if (!output.is_open())
        {
            delete[] records;
            return false;
        }

        bool firstRecord = true;

        for (int i = 0; i < index; i++)
        {
            if (deleteRecord && i == foundIndex)
                continue;

            if (!firstRecord)
                output << "\n";

            output << records[i];

            firstRecord = false;
        }

        output.close();

        bool success = !output.fail();

        delete[] records;

        return success;
    }

    void editTransaction()
    {
        int row = table->currentRow();

        if (row < 0)
        {
            showAppMessage(
                this,
                "No Selection",
                "Please select a transaction first.",
                QMessageBox::Warning
            );
            return;
        }

        QString filePath = table->item(row, 5)->text();
        QString oldRecord = table->item(row, 6)->text();

        QString amount = table->item(row, 1)->text();
        QString category = table->item(row, 2)->text();
        QString date = table->item(row, 3)->text();
        QString description = table->item(row, 4)->text();

        bool ok;

        amount = QInputDialog::getText(
            this, "Edit Amount",
            "Enter new amount:",
            QLineEdit::Normal, amount, &ok
        );

        if (!ok)
            return;

        bool validAmount;
        double amountValue = amount.toDouble(&validAmount);

        if (!validAmount || amountValue <= 0)
        {
            showAppMessage(
                this,
                "Invalid Amount",
                "Please enter a valid positive amount.",
                QMessageBox::Warning
            );
            return;
        }

        category = QInputDialog::getText(
            this, "Edit Category",
            "Enter category:",
            QLineEdit::Normal, category, &ok
        );

        if (!ok)
            return;

        if (category.trimmed().isEmpty() ||
            category.contains("|"))
        {
            showAppMessage(
                this,
                "Invalid Category",
                "Category cannot be empty or contain |.",
                QMessageBox::Warning
            );
            return;
        }

        date = QInputDialog::getText(
            this, "Edit Date",
            "Enter date:",
            QLineEdit::Normal, date, &ok
        );

        if (!ok)
            return;

        if (date.trimmed().isEmpty() || date.contains("|"))
        {
            showAppMessage(
                this,
                "Invalid Date",
                "Please enter a valid date.",
                QMessageBox::Warning
            );
            return;
        }

        description = QInputDialog::getText(
            this, "Edit Description",
            "Enter description:",
            QLineEdit::Normal, description, &ok
        );

        if (!ok)
            return;

        if (description.trimmed().isEmpty() ||
            description.contains("|"))
        {
            showAppMessage(
                this,
                "Invalid Description",
                "Description cannot be empty or contain |.",
                QMessageBox::Warning
            );
            return;
        }

        QString newRecord =
            amount + "|" + category + "|" +
            date + "|" + description;

        bool success = updateFile(
            filePath.toStdString(),
            oldRecord.toStdString(),
            newRecord.toStdString(),
            false
        );

        if (success)
        {
            showAppMessage(
                this,
                "Success",
                "Transaction updated successfully!",
                QMessageBox::Information
            );

            loadTransactions();
        }
        else
        {
            showAppMessage(
                this,
                "Update Failed",
                "Unable to update transaction.",
                QMessageBox::Critical
            );
        }
    }

    bool confirmDelete()
    {
        QDialog confirmation(this);

        confirmation.setWindowTitle("Confirm Delete");
        confirmation.setFixedSize(420, 230);

        confirmation.setStyleSheet(
            "QDialog {"
            "background-color: #FAF7F2;"
            "border: 1px solid #E5D5D5;"
            "border-radius: 12px;"
            "}"

            "QLabel {"
            "color: #493B3F;"
            "font-size: 14px;"
            "}"

            "QPushButton {"
            "background-color: #A66F7B;"
            "color: white;"
            "border: none;"
            "border-radius: 7px;"
            "padding: 9px 22px;"
            "font-weight: bold;"
            "}"

            "QPushButton:hover {"
            "background-color: #895762;"
            "}"

            "QPushButton#cancelButton {"
            "background-color: #E8DCDD;"
            "color: #493B3F;"
            "}"
        );

        QVBoxLayout *layout =
            new QVBoxLayout(&confirmation);

        QLabel *title = new QLabel("Delete Transaction?");

        title->setStyleSheet(
            "font-size: 21px;"
            "font-weight: bold;"
            "color: #704C55;"
        );

        QLabel *message = new QLabel(
            "Are you sure you want to delete this transaction?"
        );

        message->setWordWrap(true);

        QHBoxLayout *buttons = new QHBoxLayout();

        QPushButton *yesButton =
            new QPushButton("Yes, Delete");

        QPushButton *noButton =
            new QPushButton("Cancel");

        noButton->setObjectName("cancelButton");

        buttons->addStretch();
        buttons->addWidget(noButton);
        buttons->addWidget(yesButton);

        layout->addWidget(title);
        layout->addWidget(message);
        layout->addStretch();
        layout->addLayout(buttons);

        connect(
            yesButton,
            &QPushButton::clicked,
            &confirmation,
            &QDialog::accept
        );

        connect(
            noButton,
            &QPushButton::clicked,
            &confirmation,
            &QDialog::reject
        );

        return confirmation.exec() == QDialog::Accepted;
    }

    void deleteTransaction()
    {
        int row = table->currentRow();

        if (row < 0)
        {
            showAppMessage(
                this,
                "No Selection",
                "Please select a transaction first.",
                QMessageBox::Warning
            );
            return;
        }

        if (!confirmDelete())
            return;

        string filePath =
            table->item(row, 5)->text().toStdString();

        string oldRecord =
            table->item(row, 6)->text().toStdString();

        bool success = updateFile(
            filePath,
            oldRecord,
            "",
            true
        );

        if (success)
        {
            showAppMessage(
                this,
                "Success",
                "Transaction deleted successfully!",
                QMessageBox::Information
            );

            loadTransactions();
        }
        else
        {
            showAppMessage(
                this,
                "Delete Failed",
                "Unable to delete transaction.",
                QMessageBox::Critical
            );
        }
    }

public:

    TransactionHistory(string user) : username(user)
    {
        setWindowTitle("Finance Tracker - Transaction History");
        resize(1050, 650);

        setStyleSheet(
            "QDialog { background-color: #FAF7F2; }"

            "QLabel { color: #493B3F; }"

            "QLineEdit, QComboBox {"
            "background-color: white;"
            "border: 1px solid #D9C5C8;"
            "border-radius: 7px;"
            "padding: 8px;"
            "color: #493B3F;"
            "}"

            "QPushButton {"
            "background-color: #A66F7B;"
            "color: white;"
            "border: none;"
            "border-radius: 7px;"
            "padding: 9px 18px;"
            "font-weight: bold;"
            "}"

            "QPushButton:hover {"
            "background-color: #895762;"
            "}"

            "QTableWidget {"
            "background-color: white;"
            "alternate-background-color: #F8F0EF;"
            "border: 1px solid #E5D5D5;"
            "border-radius: 8px;"
            "gridline-color: #E8DCDD;"
            "color: #493B3F;"
            "}"

            "QHeaderView::section {"
            "background-color: #F0E5E2;"
            "color: #704C55;"
            "padding: 9px;"
            "font-weight: bold;"
            "border: none;"
            "}"
        );

        QVBoxLayout *layout = new QVBoxLayout(this);

        QLabel *title = new QLabel("Transaction History");

        title->setStyleSheet(
            "font-size: 25px;"
            "font-weight: bold;"
            "color: #704C55;"
        );

        QLabel *subtitle = new QLabel(
            "Search, filter, edit and manage all your transactions."
        );

        subtitle->setStyleSheet(
            "font-size: 13px;"
            "color: #88777B;"
            "margin-bottom: 8px;"
        );

        QHBoxLayout *filterLayout = new QHBoxLayout();

        searchBox = new QLineEdit();

        searchBox->setPlaceholderText(
            "Search amount, category, date or description..."
        );

        typeFilter = new QComboBox();

        typeFilter->addItems({
            "All",
            "Income",
            "Expense"
        });

        categoryFilter = new QComboBox();

        categoryFilter->addItem("All Categories");

        filterLayout->addWidget(searchBox, 3);
        filterLayout->addWidget(typeFilter, 1);
        filterLayout->addWidget(categoryFilter, 1);

        table = new QTableWidget();

        table->setColumnCount(7);

        table->setHorizontalHeaderLabels({
            "Type",
            "Amount (Rs.)",
            "Category",
            "Date",
            "Description",
            "File Path",
            "Original Record"
        });

        table->horizontalHeader()->setSectionResizeMode(
            QHeaderView::Stretch
        );

        table->setColumnHidden(5, true);
        table->setColumnHidden(6, true);

        table->setEditTriggers(
            QAbstractItemView::NoEditTriggers
        );

        table->setSelectionBehavior(
            QAbstractItemView::SelectRows
        );

        table->setSelectionMode(
            QAbstractItemView::SingleSelection
        );

        table->setAlternatingRowColors(true);

        QHBoxLayout *buttonLayout = new QHBoxLayout();

        QPushButton *editButton =
            new QPushButton("Edit Transaction");

        QPushButton *deleteButton =
            new QPushButton("Delete Transaction");

        QPushButton *refreshButton =
            new QPushButton("Refresh");

        buttonLayout->addWidget(editButton);
        buttonLayout->addWidget(deleteButton);
        buttonLayout->addStretch();
        buttonLayout->addWidget(refreshButton);

        layout->addWidget(title);
        layout->addWidget(subtitle);
        layout->addLayout(filterLayout);
        layout->addWidget(table);
        layout->addLayout(buttonLayout);

        connect(
            searchBox,
            &QLineEdit::textChanged,
            this,
            [this]() { applyFilters(); }
        );

        connect(
            typeFilter,
            &QComboBox::currentTextChanged,
            this,
            [this]() { applyFilters(); }
        );

        connect(
            categoryFilter,
            &QComboBox::currentTextChanged,
            this,
            [this]() { applyFilters(); }
        );

        connect(
            editButton,
            &QPushButton::clicked,
            this,
            [this]() { editTransaction(); }
        );

        connect(
            deleteButton,
            &QPushButton::clicked,
            this,
            [this]() { deleteTransaction(); }
        );

        connect(
            refreshButton,
            &QPushButton::clicked,
            this,
            [this]() { loadTransactions(); }
        );

        loadTransactions();
    }
};

// ================= REPORT CHART =================


class ReportChart : public QWidget
{
public:

    enum ChartType
    {
        Comparison,
        Categories,
        Trend
    };

private:

    ChartType type;

    double income;
    double expenses;

    QMap<QString, double> categoryData;
    QMap<QString, double> incomeTrend;
    QMap<QString, double> expenseTrend;

public:

    ReportChart(
        ChartType chartType,
        double totalIncome,
        double totalExpenses,
        QMap<QString, double> categories,
        QMap<QString, double> monthlyIncome,
        QMap<QString, double> monthlyExpenses,
        QWidget *parent = nullptr
    ) : QWidget(parent)
    {
        type = chartType;

        income = totalIncome;
        expenses = totalExpenses;

        categoryData = categories;
        incomeTrend = monthlyIncome;
        expenseTrend = monthlyExpenses;

        setMinimumHeight(280);
        setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Preferred
        );
    }

protected:

    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);

        painter.setRenderHint(QPainter::Antialiasing);

        painter.setPen(QColor("#493B3F"));

        QFont headingFont("Segoe UI", 12);
        headingFont.setBold(true);

        painter.setFont(headingFont);

        // ================= BAR CHART =================

        if (type == Comparison)
        {
            painter.drawText(
                15, 25,
                "Income vs Expenses"
            );

            double maximum = qMax(income, expenses);

            if (maximum <= 0)
                maximum = 1;

            int chartWidth = width() - 50;

            int barWidth =
                qMax(20, (chartWidth - 50) / 2);

            int baseY = height() - 55;
            int maxHeight = height() - 115;

            int incomeHeight =
                static_cast<int>(
                    (income / maximum) * maxHeight
                );

            int expenseHeight =
                static_cast<int>(
                    (expenses / maximum) * maxHeight
                );

            painter.setBrush(QColor("#8BA58A"));
            painter.setPen(Qt::NoPen);

            painter.drawRoundedRect(
                25,
                baseY - incomeHeight,
                barWidth,
                incomeHeight,
                7, 7
            );

            painter.setBrush(QColor("#C77D86"));

            painter.drawRoundedRect(
                35 + barWidth,
                baseY - expenseHeight,
                barWidth,
                expenseHeight,
                7, 7
            );

            painter.setPen(QColor("#493B3F"));

            painter.drawText(
                25, baseY + 22,
                "Income"
            );

            painter.drawText(
                35 + barWidth,
                baseY + 22,
                "Expenses"
            );
        }

        // ================= PIE CHART =================

        else if (type == Categories)
        {
            painter.drawText(
                15, 25,
                "Expense Categories"
            );

            double total = 0;

            for (auto it = categoryData.begin();
                 it != categoryData.end(); ++it)
            {
                total += it.value();
            }

            if (total <= 0)
            {
                painter.drawText(
                    20, 90,
                    "No expense records available."
                );

                return;
            }

            QList<QColor> colors = {
                QColor("#A66F7B"),
                QColor("#8BA58A"),
                QColor("#D9AE91"),
                QColor("#987C9E"),
                QColor("#C77D86"),
                QColor("#B5A17D")
            };

            int x = 20;
            int y = 55;

            int diameter =
                qMin(175, height() - 85);

            int startAngle = 0;
            int colorIndex = 0;

            for (auto it = categoryData.begin();
                 it != categoryData.end(); ++it)
            {
                int spanAngle =
                    static_cast<int>(
                        (it.value() / total) * 5760
                    );

                painter.setBrush(
                    colors[colorIndex % colors.size()]
                );

                painter.setPen(Qt::NoPen);

                painter.drawPie(
                    x, y,
                    diameter, diameter,
                    startAngle, spanAngle
                );

                startAngle += spanAngle;

                int legendX = x + diameter + 20;
                int legendY = 75 + colorIndex * 30;

                painter.setBrush(
                    colors[colorIndex % colors.size()]
                );

                painter.drawEllipse(
                    legendX,
                    legendY,
                    11, 11
                );

                painter.setPen(QColor("#493B3F"));

                painter.drawText(
                    legendX + 18,
                    legendY + 11,
                    it.key() + " (" +
                    QString::number(it.value(), 'f', 0)
                    + ")"
                );

                colorIndex++;
            }
        }

        // ================= MONTHLY TREND =================

        else if (type == Trend)
        {
            painter.drawText(
                15, 25,
                "Monthly Financial Trend"
            );

            if (incomeTrend.isEmpty() &&
                expenseTrend.isEmpty())
            {
                painter.drawText(
                    20, 90,
                    "No monthly records available."
                );

                return;
            }

            QStringList months;

            for (auto it = incomeTrend.begin();
                 it != incomeTrend.end(); ++it)
            {
                if (!months.contains(it.key()))
                    months.append(it.key());
            }

            for (auto it = expenseTrend.begin();
                 it != expenseTrend.end(); ++it)
            {
                if (!months.contains(it.key()))
                    months.append(it.key());
            }

            std::sort(months.begin(), months.end());

            if (months.size() > 6)
                months = months.mid(months.size() - 6);

            double maximum = 0;

            for (const QString &month : months)
            {
                maximum = qMax(
                    maximum,
                    incomeTrend.value(month)
                );

                maximum = qMax(
                    maximum,
                    expenseTrend.value(month)
                );
            }

            if (maximum <= 0)
                maximum = 1;

            int left = 55;
            int right = width() - 30;
            int top = 65;
            int bottom = height() - 65;

            painter.setPen(QColor("#D8C8C8"));

            painter.drawLine(
                left, bottom,
                right, bottom
            );

            painter.drawLine(
                left, top,
                left, bottom
            );

            QPolygon incomePoints;
            QPolygon expensePoints;

            int count = months.size();

            for (int i = 0; i < count; i++)
            {
                int x = left;

                if (count == 1)
                {
                    x = (left + right) / 2;
                }
                else
                {
                    x = left +
                        i * (right - left) / (count - 1);
                }

                int incomeY = bottom -
                    static_cast<int>(
                        (incomeTrend.value(months[i]) /
                        maximum) * (bottom - top)
                    );

                int expenseY = bottom -
                    static_cast<int>(
                        (expenseTrend.value(months[i]) /
                        maximum) * (bottom - top)
                    );

                incomePoints << QPoint(x, incomeY);
                expensePoints << QPoint(x, expenseY);

                QString monthName =
                    QDate::fromString(
                        months[i], "yyyy-MM"
                    ).toString("MMM");

                painter.setPen(QColor("#493B3F"));

                painter.drawText(
                    x - 18,
                    bottom + 22,
                    monthName
                );
            }

            // INCOME LINE

            painter.setPen(
                QPen(QColor("#8BA58A"), 3)
            );

            if (incomePoints.size() > 1)
                painter.drawPolyline(incomePoints);

            // EXPENSE LINE

            painter.setPen(
                QPen(QColor("#C77D86"), 3)
            );

            if (expensePoints.size() > 1)
                painter.drawPolyline(expensePoints);

            // INCOME MARKERS

            painter.setBrush(QColor("#8BA58A"));
            painter.setPen(Qt::NoPen);

            for (const QPoint &point : incomePoints)
            {
                painter.drawEllipse(
                    point, 6, 6
                );
            }

            // EXPENSE MARKERS

            painter.setBrush(QColor("#C77D86"));

            for (const QPoint &point : expensePoints)
            {
                painter.drawEllipse(
                    point, 6, 6
                );
            }

            // LEGEND

            painter.setPen(QColor("#8BA58A"));

            painter.drawText(
                45,
                height() - 8,
                "Income"
            );

            painter.setPen(QColor("#C77D86"));

            painter.drawText(
                115,
                height() - 8,
                "Expenses"
            );
        }
    }
};

// ================= FINANCIAL REPORTS =================

class FinancialReports : public QDialog
{
private:

    string username;

    string getFilePath(string type)
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data/";

        return (folder +
            QString::fromStdString(username) +
            "_" + QString::fromStdString(type) +
            ".txt").toStdString();
    }

    double calculateTotal(string path)
    {
        ifstream file(path);

        string line;
        double total = 0;

        while (getline(file, line))
        {
            size_t p = line.find('|');

            if (p == string::npos)
                continue;

            try
            {
                total += stod(line.substr(0, p));
            }
            catch (...)
            {
                continue;
            }
        }

        return total;
    }

    QMap<QString, double> getCategoryData()
    {
        QMap<QString, double> categories;

        ifstream file(getFilePath("expenses"));

        string line;

        while (getline(file, line))
        {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);

            if (p1 == string::npos ||
                p2 == string::npos)
                continue;

            try
            {
                double amount = stod(line.substr(0, p1));

                QString category = QString::fromStdString(
                    line.substr(p1 + 1, p2 - p1 - 1)
                );

                categories[category] += amount;
            }
            catch (...)
            {
                continue;
            }
        }

        return categories;
    }

    void loadMonthlyData(
        string type,
        QMap<QString, double> &monthlyData
    )
    {
        ifstream file(getFilePath(type));

        string line;

        while (getline(file, line))
        {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (p1 == string::npos ||
                p2 == string::npos ||
                p3 == string::npos)
                continue;

            try
            {
                double amount = stod(line.substr(0, p1));

                string dateText =
                    line.substr(p2 + 1, p3 - p2 - 1);

                QDate date = QDate::fromString(
                    QString::fromStdString(dateText),
                    "dd-MM-yyyy"
                );

                if (!date.isValid())
                    continue;

                QString month = date.toString("yyyy-MM");

                monthlyData[month] += amount;
            }
            catch (...)
            {
                continue;
            }
        }
    }

    double getBudget()
    {
        ifstream file(
            (QCoreApplication::applicationDirPath() +
            "/data/" +
            QString::fromStdString(username) +
            "_budget.txt").toStdString()
        );

        double budget = 0;

        if (file)
            file >> budget;

        return budget;
    }

    QFrame* createReportCard(
        QString heading,
        QString amount,
        QString accent
    )
    {
        QFrame *card = new QFrame();

        card->setMinimumHeight(100);

        card->setStyleSheet(
            "QFrame#reportCard {"
            "background-color: #F0E5E2;"
            "border: none;"
            "border-left: 5px solid " + accent + ";"
            "border-radius: 12px;"
            "}"
        );

        card->setObjectName("reportCard");

        QVBoxLayout *layout = new QVBoxLayout(card);

        QLabel *title = new QLabel(heading);

        title->setStyleSheet(
            "font-size: 12px;"
            "font-weight: bold;"
            "color: #806D70;"
            "border: none;"
            "background: transparent;"
        );

        QLabel *value = new QLabel(amount);

        value->setStyleSheet(
            "font-size: 20px;"
            "font-weight: bold;"
            "color: #493B3F;"
            "border: none;"
            "background: transparent;"
        );

        layout->addWidget(title);
        layout->addWidget(value);

        return card;
    }

public:

    FinancialReports(string user) : username(user)
    {
        setWindowTitle("Finance Tracker - Financial Reports");

        resize(1050, 850);
        setMinimumSize(850, 700);

        QWidget *content = new QWidget();

        QVBoxLayout *mainLayout =
            new QVBoxLayout(content);

        mainLayout->setContentsMargins(25, 20, 25, 20);
        mainLayout->setSpacing(14);

        // HEADER

        QLabel *brand = new QLabel("FINANCE TRACKER");

        brand->setStyleSheet(
            "font-size: 12px;"
            "font-weight: bold;"
            "letter-spacing: 3px;"
            "color: #A66F7B;"
        );

        QLabel *title =
            new QLabel("Financial Reports");

        title->setStyleSheet(
            "font-size: 28px;"
            "font-weight: bold;"
            "color: #493B3F;"
        );

        QLabel *subtitle = new QLabel(
            "Understand your financial performance at a glance."
        );

        subtitle->setStyleSheet(
            "font-size: 13px;"
            "color: #806D70;"
        );

        mainLayout->addWidget(brand);
        mainLayout->addWidget(title);
        mainLayout->addWidget(subtitle);

        // CALCULATIONS

        double totalIncome =
            calculateTotal(getFilePath("income"));

        double totalExpenses =
            calculateTotal(getFilePath("expenses"));

        double savings = totalIncome - totalExpenses;

        double budget = getBudget();

        // SUMMARY CARDS

        QGridLayout *summaryLayout =
            new QGridLayout();

        summaryLayout->setSpacing(12);

        summaryLayout->addWidget(
            createReportCard(
                "TOTAL INCOME",
                "Rs. " + QString::number(totalIncome, 'f', 2),
                "#8BA58A"
            ),
            0, 0
        );

        summaryLayout->addWidget(
            createReportCard(
                "TOTAL EXPENSES",
                "Rs. " + QString::number(totalExpenses, 'f', 2),
                "#C77D86"
            ),
            0, 1
        );

        summaryLayout->addWidget(
            createReportCard(
                "NET SAVINGS",
                "Rs. " + QString::number(savings, 'f', 2),
                "#8BA58A"
            ),
            1, 0
        );

        summaryLayout->addWidget(
            createReportCard(
                "MONTHLY BUDGET",
                "Rs. " + QString::number(budget, 'f', 2),
                "#A66F7B"
            ),
            1, 1
        );

        mainLayout->addLayout(summaryLayout);

        // GRAPH DATA

        QMap<QString, double> categories;
        QMap<QString, double> monthlyIncome;
        QMap<QString, double> monthlyExpenses;

        categories = getCategoryData();

        loadMonthlyData("income", monthlyIncome);
        loadMonthlyData("expenses", monthlyExpenses);

        // GRAPH CARDS

        QGridLayout *chartsLayout =
            new QGridLayout();

        chartsLayout->setSpacing(14);

        ReportChart *comparisonChart =
            new ReportChart(
                ReportChart::Comparison,
                totalIncome,
                totalExpenses,
                categories,
                monthlyIncome,
                monthlyExpenses
            );

        ReportChart *categoryChart =
            new ReportChart(
                ReportChart::Categories,
                totalIncome,
                totalExpenses,
                categories,
                monthlyIncome,
                monthlyExpenses
            );

        ReportChart *trendChart =
            new ReportChart(
                ReportChart::Trend,
                totalIncome,
                totalExpenses,
                categories,
                monthlyIncome,
                monthlyExpenses
            );

        QFrame *comparisonCard = new QFrame();
        QFrame *categoryCard = new QFrame();
        QFrame *trendCard = new QFrame();

        comparisonCard->setObjectName("chartCard");
        categoryCard->setObjectName("chartCard");
        trendCard->setObjectName("chartCard");

        QString cardStyle =
            "QFrame#chartCard {"
            "background-color: white;"
            "border: 1px solid #E8DADB;"
            "border-radius: 13px;"
            "}";

        comparisonCard->setStyleSheet(cardStyle);
        categoryCard->setStyleSheet(cardStyle);
        trendCard->setStyleSheet(cardStyle);

        QVBoxLayout *comparisonLayout =
            new QVBoxLayout(comparisonCard);

        QVBoxLayout *categoryLayout =
            new QVBoxLayout(categoryCard);

        QVBoxLayout *trendLayout =
            new QVBoxLayout(trendCard);

        comparisonLayout->addWidget(comparisonChart);
        categoryLayout->addWidget(categoryChart);
        trendLayout->addWidget(trendChart);

        chartsLayout->addWidget(comparisonCard, 0, 0);
        chartsLayout->addWidget(categoryCard, 0, 1);
        chartsLayout->addWidget(trendCard, 1, 0, 1, 2);

        mainLayout->addLayout(chartsLayout);

        // CLOSE BUTTON

        QPushButton *closeButton =
            new QPushButton("CLOSE");

        closeButton->setFixedHeight(42);

        connect(
            closeButton,
            &QPushButton::clicked,
            this,
            &QDialog::close
        );

        mainLayout->addWidget(closeButton);

        // SCROLL AREA

        QScrollArea *scroll = new QScrollArea();

        scroll->setWidget(content);
        scroll->setWidgetResizable(true);
        scroll->setFrameShape(QFrame::NoFrame);

        QVBoxLayout *windowLayout =
            new QVBoxLayout(this);

        windowLayout->setContentsMargins(0, 0, 0, 0);
        windowLayout->addWidget(scroll);
    }
};
// ================= DASHBOARD =================

class Dashboard : public QWidget
{
private:

    QLabel *incomeValue;
    QLabel *expenseValue;
    QLabel *savingValue;
    QLabel *budgetValue;

    double calculateTotal(string filePath)
    {
        ifstream file(filePath);
        string line;
        double total = 0;

        while (getline(file, line))
        {
            size_t position = line.find('|');

            if (position != string::npos)
            {
                try
                {
                    total += stod(line.substr(0, position));
                }
                catch (...)
                {
                    continue;
                }
            }
        }

        file.close();
        return total;
    }

    double getBudget(string username)
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data/";

        string path = (folder +
            QString::fromStdString(username) +
            "_budget.txt").toStdString();

        ifstream file(path);

        double budget = 0;

        if (file)
            file >> budget;

        file.close();

        return budget;
    }

    QWidget* createCard(QString heading, QLabel *&value,
                        QString accent)
    {
        QFrame *card = new QFrame();
        card->setObjectName("summaryCard");

        card->setStyleSheet(
            "QFrame#summaryCard {"
            "background-color: #F0E5E2;"
            "border: none;"
            "border-left: 5px solid " + accent + ";"
            "border-radius: 12px;"
            "}"
        );

        QVBoxLayout *cardLayout = new QVBoxLayout(card);

        QLabel *title = new QLabel(heading);

        title->setStyleSheet(
            "font-size: 14px;"
            "font-weight: bold;"
            "color: #806D70;"
            "border: none;"
        );

        value = new QLabel("Rs. 0.00");

        value->setStyleSheet(
            "font-size: 23px;"
            "font-weight: bold;"
            "color: #493B3F;"
            "border: none;"
        );

        cardLayout->addWidget(title);
        cardLayout->addWidget(value);

        card->setMinimumHeight(105);

        return card;
    }

    void updateDashboard(string username)
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data/";

        string incomePath =
            (folder + QString::fromStdString(username)
             + "_income.txt").toStdString();

        string expensePath =
            (folder + QString::fromStdString(username)
             + "_expenses.txt").toStdString();

        double income = calculateTotal(incomePath);
        double expenses = calculateTotal(expensePath);
        double savings = income - expenses;
        double budget = getBudget(username);

        incomeValue->setText(
            "Rs. " + QString::number(income, 'f', 2)
        );

        expenseValue->setText(
            "Rs. " + QString::number(expenses, 'f', 2)
        );

        savingValue->setText(
            "Rs. " + QString::number(savings, 'f', 2)
        );

        budgetValue->setText(
            "Rs. " + QString::number(budget, 'f', 2)
        );
    }

public:

    Dashboard(string username)
    {
        setWindowTitle("Finance Tracker - Dashboard");
        resize(1050, 720);
        setMinimumSize(900, 650);

        QVBoxLayout *mainLayout = new QVBoxLayout(this);

        mainLayout->setContentsMargins(35, 25, 35, 25);
        mainLayout->setSpacing(18);

        // HEADER

        QLabel *brand = new QLabel("FINANCE TRACKER");

        brand->setStyleSheet(
            "font-size: 13px;"
            "font-weight: bold;"
            "letter-spacing: 3px;"
            "color: #A66F7B;"
        );

        QLabel *welcome = new QLabel(
            QString("Welcome back, %1!")
            .arg(QString::fromStdString(username))
        );

        welcome->setStyleSheet(
            "font-size: 30px;"
            "font-weight: bold;"
            "color: #493B3F;"
        );

        QLabel *subtitle = new QLabel(
            "Here's an overview of your finances."
        );

        subtitle->setStyleSheet(
            "font-size: 14px;"
            "color: #806D70;"
        );

        mainLayout->addWidget(brand);
        mainLayout->addWidget(welcome);
        mainLayout->addWidget(subtitle);

        // SUMMARY CARDS

        QGridLayout *summaryLayout = new QGridLayout();

        summaryLayout->setSpacing(15);

        summaryLayout->addWidget(
            createCard("TOTAL INCOME", incomeValue, "#8BA58A"),
            0, 0
        );

        summaryLayout->addWidget(
            createCard("TOTAL EXPENSES", expenseValue, "#C77D86"),
            0, 1
        );

        summaryLayout->addWidget(
            createCard("NET SAVINGS", savingValue, "#8BA58A"),
            1, 0
        );

        summaryLayout->addWidget(
            createCard("MONTHLY BUDGET", budgetValue, "#A66F7B"),
            1, 1
        );

        mainLayout->addSpacing(10);
        mainLayout->addLayout(summaryLayout);

        // QUICK ACTIONS

        QLabel *sectionTitle = new QLabel("Manage Your Finances");

        sectionTitle->setStyleSheet(
            "font-size: 21px;"
            "font-weight: bold;"
            "color: #704C55;"
        );

        mainLayout->addSpacing(12);
        mainLayout->addWidget(sectionTitle);

        QPushButton *incomeBtn =
            new QPushButton("Manage Income");

        QPushButton *expenseBtn =
            new QPushButton("Manage Expenses");

        QPushButton *budgetBtn =
            new QPushButton("Manage Budget");

        QPushButton *historyBtn =
            new QPushButton("Transaction History");

        QPushButton *reportBtn =
            new QPushButton("Financial Reports");

        QPushButton *buttons[] = {
            incomeBtn,
            expenseBtn,
            budgetBtn,
            historyBtn,
            reportBtn
        };

        for (int i = 0; i < 5; i++)
        {
            buttons[i]->setMinimumHeight(48);

            buttons[i]->setStyleSheet(
                "QPushButton {"
                "background-color: #A66F7B;"
                "color: white;"
                "font-size: 14px;"
                "font-weight: bold;"
                "border: none;"
                "border-radius: 16px;"
                "padding: 12px;"
                "}"
                "QPushButton:hover {"
                "background-color: #895966;"
                "}"
                "QPushButton:pressed {"
                "background-color: #704653;"
                "}"
            );
        }

        QGridLayout *buttonLayout = new QGridLayout();

        buttonLayout->setSpacing(12);

        buttonLayout->addWidget(incomeBtn, 0, 0);
        buttonLayout->addWidget(expenseBtn, 0, 1);
        buttonLayout->addWidget(budgetBtn, 1, 0);
        buttonLayout->addWidget(historyBtn, 1, 1);
        buttonLayout->addWidget(reportBtn, 2, 0, 1, 2);

        mainLayout->addLayout(buttonLayout);

        // FOOTER

        QLabel *footer = new QLabel(
            "Make every rupee count."
        );

        footer->setAlignment(Qt::AlignCenter);

        footer->setStyleSheet(
            "font-size: 12px;"
            "color: #9A8588;"
        );

        mainLayout->addStretch();
        mainLayout->addWidget(footer);

        // INITIAL UPDATE

        updateDashboard(username);

        // BUTTON CONNECTIONS

        connect(incomeBtn, &QPushButton::clicked, this, [this, username]()
        {
            IncomeManager *window = new IncomeManager(username);

            window->setAttribute(Qt::WA_DeleteOnClose);

            connect(window, &QObject::destroyed, this, [this, username]()
            {
                updateDashboard(username);
            });

            window->show();
        });

        connect(expenseBtn, &QPushButton::clicked, this, [this, username]()
        {
            ExpenseManager *window = new ExpenseManager(username);

            window->setAttribute(Qt::WA_DeleteOnClose);

            connect(window, &QObject::destroyed, this, [this, username]()
            {
                updateDashboard(username);
            });

            window->show();
        });

        connect(budgetBtn, &QPushButton::clicked, this, [this, username]()
        {
            BudgetManager *window = new BudgetManager(username);

            window->setAttribute(Qt::WA_DeleteOnClose);

            connect(window, &QObject::destroyed, this, [this, username]()
            {
                updateDashboard(username);
            });

            window->show();
        });

        connect(historyBtn, &QPushButton::clicked, this, [username]()
        {
            TransactionHistory *window =
                new TransactionHistory(username);

            window->setAttribute(Qt::WA_DeleteOnClose);
            window->show();
        });

        connect(reportBtn, &QPushButton::clicked, this, [username]()
        {
            FinancialReports *window =
                new FinancialReports(username);

            window->setAttribute(Qt::WA_DeleteOnClose);
            window->show();
        });
    }
};
// ================= AUTHENTICATION =================

class AuthWindow : public QWidget
{
private:

    string getFilePath()
    {
        QString folder =
            QCoreApplication::applicationDirPath() + "/data";

        QDir().mkpath(folder);

        return (folder + "/users.txt").toStdString();
    }

    bool userExists(string username)
    {
        ifstream file(getFilePath());

        string line;

        while (getline(file, line))
        {
            size_t position = line.find('|');

            if (position != string::npos)
            {
                string savedUsername = line.substr(0, position);

                if (savedUsername == username)
                    return true;
            }
        }

        return false;
    }

    void registerUser()
{
    QDialog dialog(this);

    dialog.setWindowTitle("Create Your Account");
    dialog.setFixedSize(460, 370);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(35, 25, 35, 30);
    layout->setSpacing(15);

    QLabel *title = new QLabel("Create Account");

    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "font-size: 27px;"
        "font-weight: bold;"
        "color: #704C55;"
    );

    QLabel *subtitle = new QLabel(
        "Start managing your finances today."
    );

    subtitle->setAlignment(Qt::AlignCenter);

    QFormLayout *form = new QFormLayout();
    form->setSpacing(15);

    QLineEdit *newUsername = new QLineEdit();
    QLineEdit *newPassword = new QLineEdit();

    newUsername->setPlaceholderText("Choose a username");
    newPassword->setPlaceholderText("Create a password");

    newPassword->setEchoMode(QLineEdit::Password);

    newUsername->setMinimumHeight(42);
    newPassword->setMinimumHeight(42);

    form->addRow("Username:", newUsername);
    form->addRow("Password:", newPassword);

    QPushButton *saveButton =
        new QPushButton("CREATE ACCOUNT");

    saveButton->setMinimumHeight(48);

    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(15);
    layout->addLayout(form);
    layout->addSpacing(15);
    layout->addWidget(saveButton);

    connect(saveButton, &QPushButton::clicked, [&]()
    {
        string username = newUsername->text().toStdString();
        string password = newPassword->text().toStdString();

        if (username.empty() || password.empty())
        {
            showAppMessage(
                &dialog, "Missing Information",
                "Please fill in all fields.",
                QMessageBox::Warning
            );
            return;
        }

        if (username.find('|') != string::npos ||
            password.find('|') != string::npos)
        {
            showAppMessage(
                &dialog, "Invalid Character",
                "The | character is not allowed.",
                QMessageBox::Warning
            );
            return;
        }

        if (userExists(username))
        {
            showAppMessage(
                &dialog, "Account Exists",
                "This username is already registered.",
                QMessageBox::Warning
            );
            return;
        }

        User user(username, password);

        ofstream file(getFilePath(), ios::app);

        if (!file)
        {
            showAppMessage(
                &dialog, "Error",
                "Unable to save account information.",
                QMessageBox::Critical
            );
            return;
        }

        file << user.getUsername() << "|"
             << user.getPassword() << "\n";

        file.close();

        showAppMessage(
            &dialog, "Account Created!",
            "Your account has been created successfully.",
            QMessageBox::Information
        );

        dialog.accept();
    });

    dialog.exec();
}

    void loginUser()
{
    QDialog dialog(this);

    dialog.setWindowTitle("Welcome Back");
    dialog.resize(460, 370);
    dialog.setMinimumSize(460, 370);

    QVBoxLayout *layout = new QVBoxLayout(&dialog);

    layout->setContentsMargins(35, 25, 35, 30);
    layout->setSpacing(15);

    QLabel *title = new QLabel("Welcome Back!");

    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "font-size: 27px;"
        "font-weight: bold;"
        "color: #704C55;"
    );

    QLabel *subtitle = new QLabel(
        "Login to continue managing your finances."
    );

    subtitle->setAlignment(Qt::AlignCenter);

    subtitle->setStyleSheet(
        "font-size: 13px;"
        "color: #806D70;"
    );

    QFormLayout *form = new QFormLayout();

    form->setSpacing(15);
    form->setLabelAlignment(Qt::AlignLeft);

    QLineEdit *loginUsername = new QLineEdit();
    QLineEdit *loginPassword = new QLineEdit();

    loginUsername->setPlaceholderText("Enter your username");
    loginPassword->setPlaceholderText("Enter your password");

    loginPassword->setEchoMode(QLineEdit::Password);

    loginUsername->setMinimumHeight(42);
    loginPassword->setMinimumHeight(42);

    form->addRow("Username:", loginUsername);
    form->addRow("Password:", loginPassword);

    QPushButton *loginButton = new QPushButton("LOGIN");

    loginButton->setMinimumHeight(48);

    loginButton->setStyleSheet(
        "background-color: #A66F7B;"
        "color: white;"
        "font-size: 15px;"
        "font-weight: bold;"
        "border-radius: 9px;"
    );

    layout->addWidget(title);
    layout->addWidget(subtitle);
    layout->addSpacing(15);
    layout->addLayout(form);
    layout->addSpacing(15);
    layout->addWidget(loginButton);

    connect(loginButton, &QPushButton::clicked, [&]()
    {
        string username =
            loginUsername->text().toStdString();

        string password =
            loginPassword->text().toStdString();

        if (username.empty() || password.empty())
        {
            QMessageBox::warning(
                &dialog,
                "Missing Information",
                "Please enter both username and password."
            );

            return;
        }

        ifstream file(getFilePath());

        string line;
        bool authenticated = false;

        while (getline(file, line))
        {
            size_t position = line.find('|');

            if (position == string::npos)
                continue;

            string savedUsername = line.substr(0, position);
            string savedPassword = line.substr(position + 1);

            if (savedUsername == username &&
                savedPassword == password)
            {
                authenticated = true;
                break;
            }
        }

        file.close();

        if (authenticated)
        {
            showAppMessage(
    &dialog,
    "Welcome Back!",
    "Login successful! Welcome to Finance Tracker.",
    QMessageBox::Information
);

            Dashboard *dashboard = new Dashboard(username);

            connect(dashboard, &QObject::destroyed,
                    this, [this]()
            {
                this->show();
            });

            dashboard->show();

            dialog.accept();
            this->hide();
        }
        else
        {
            showAppMessage(
    &dialog,
    "Login Failed",
    "Invalid username or password. Please try again.",
    QMessageBox::Warning
);
        }
    });

    dialog.exec();
}

public:

    AuthWindow()
    {
      setWindowTitle("Finance Tracker");
    resize(1000, 680);
    setMinimumSize(850, 600);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(80, 35, 80, 30);
    mainLayout->setSpacing(12);

    // BRAND

    QLabel *brand = new QLabel("FINANCE TRACKER");

    brand->setAlignment(Qt::AlignCenter);

    brand->setStyleSheet(
        "font-size: 15px;"
        "font-weight: bold;"
        "color: #A66F7B;"
        "letter-spacing: 4px;"
    );

    // MAIN TITLE

    QLabel *title = new QLabel(
        "Your Money. Your Goals. Your Future."
    );

    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "font-size: 32px;"
        "font-weight: bold;"
        "color: #493B3F;"
        "padding: 8px;"
    );

    // SUBTITLE

    QLabel *subtitle = new QLabel(
        "A simpler way to understand, organize and manage your finances."
    );

    subtitle->setAlignment(Qt::AlignCenter);

    subtitle->setStyleSheet(
        "font-size: 14px;"
        "color: #806D70;"
        "padding: 5px;"
    );

    // FEATURE CARD

    QWidget *card = new QWidget();

    card->setMaximumWidth(680);

    card->setStyleSheet(
        "background-color: #F0E5E2;"
        "border-radius: 18px;"
    );

    QVBoxLayout *cardLayout = new QVBoxLayout(card);

    cardLayout->setContentsMargins(35, 25, 35, 25);
    cardLayout->setSpacing(14);

    QLabel *cardTitle = new QLabel(
        "Everything you need, in one place."
    );

    cardTitle->setAlignment(Qt::AlignCenter);

    cardTitle->setStyleSheet(
        "font-size: 21px;"
        "font-weight: bold;"
        "color: #704C55;"
    );

    QLabel *feature1 = new QLabel(
        "01     Track Income & Expenses"
    );

    QLabel *feature2 = new QLabel(
        "02     Plan Monthly Budgets"
    );

    QLabel *feature3 = new QLabel(
        "03     Monitor Savings & Reports"
    );

    QString featureStyle =
        "font-size: 15px;"
        "color: #59484C;"
        "padding: 7px;"
        "background-color: #FAF7F2;"
        "border-radius: 7px;";

    feature1->setStyleSheet(featureStyle);
    feature2->setStyleSheet(featureStyle);
    feature3->setStyleSheet(featureStyle);

    cardLayout->addWidget(cardTitle);
    cardLayout->addSpacing(8);
    cardLayout->addWidget(feature1);
    cardLayout->addWidget(feature2);
    cardLayout->addWidget(feature3);

    // BUTTONS

    QPushButton *loginButton = new QPushButton("LOGIN");

    QPushButton *registerButton =
        new QPushButton("CREATE YOUR ACCOUNT");

    loginButton->setMinimumHeight(48);
    registerButton->setMinimumHeight(48);

    loginButton->setMaximumWidth(320);
    registerButton->setMaximumWidth(320);

    loginButton->setStyleSheet(
        "background-color: #A66F7B;"
        "color: white;"
        "font-size: 15px;"
        "font-weight: bold;"
        "border-radius: 9px;"
    );

    registerButton->setStyleSheet(
        "background-color: #DCE5D9;"
        "color: #536B55;"
        "font-size: 15px;"
        "font-weight: bold;"
        "border-radius: 9px;"
    );

    // FOOTER

    QLabel *footer = new QLabel(
        "Make every rupee count."
    );

    footer->setAlignment(Qt::AlignCenter);

    footer->setStyleSheet(
        "font-size: 12px;"
        "color: #9A8588;"
    );

    // LAYOUT

    mainLayout->addWidget(brand);
    mainLayout->addSpacing(12);
    mainLayout->addWidget(title);
    mainLayout->addWidget(subtitle);
    mainLayout->addSpacing(15);

    mainLayout->addWidget(card, 0, Qt::AlignCenter);

    mainLayout->addSpacing(12);

    mainLayout->addWidget(loginButton, 0, Qt::AlignCenter);
    mainLayout->addWidget(registerButton, 0, Qt::AlignCenter);

    mainLayout->addStretch();
    mainLayout->addWidget(footer);

    // CONNECTIONS

    connect(loginButton, &QPushButton::clicked,
            this, &AuthWindow::loginUser);

    connect(registerButton, &QPushButton::clicked,
            this, &AuthWindow::registerUser);

    }
};

// ================= MAIN FUNCTION =================

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setStyleSheet(R"(
    QWidget {
        background-color: #FAF7F2;
        color: #493B3F;
        font-family: 'Segoe UI';
        font-size: 13px;
    }

    QLabel {
        color: #493B3F;
        padding: 3px;
    }

    QPushButton {
        background-color: #A66F7B;
        color: white;
        border: none;
        border-radius: 8px;
        padding: 11px;
        font-weight: bold;
        min-height: 20px;
    }

    QPushButton:hover {
        background-color: #895966;
    }

    QPushButton:pressed {
        background-color: #704653;
    }

    QLineEdit, QDoubleSpinBox, QDateEdit, QComboBox {
        background-color: #FFFFFF;
        border: 1px solid #DDC9CA;
        border-radius: 6px;
        padding: 8px;
        color: #493B3F;
    }

    QLineEdit:focus, QDoubleSpinBox:focus,
    QDateEdit:focus, QComboBox:focus {
        border: 2px solid #B7838D;
    }

    QTableWidget {
        background-color: white;
        alternate-background-color: #F5ECEB;
        gridline-color: #E8DADB;
        border: 1px solid #E4D3D3;
        border-radius: 8px;
    }

    QHeaderView::section {
        background-color: #EBD9D9;
        color: #493B3F;
        padding: 10px;
        border: none;
        font-weight: bold;
    }

    QDialog {
        background-color: #FAF7F2;
    }
)");

    AuthWindow window;
    window.show();

    return app.exec();
}