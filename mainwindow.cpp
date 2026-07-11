#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ১. ক্যালকুলেটর উইন্ডোর টাইটেল ও সাইজ ফিক্সড করা
    this->setWindowTitle("Modern Calculator");
    this->setFixedSize(320, 480);

    // ২. সেন্ট্রাল উইজেট এবং লেআউট তৈরি করা
    // এর ফলে মেনুবার নষ্ট না হয়ে তার নিচেই ক্যালকুলেটরটি তৈরি হবে
    QWidget *centralWidget = new QWidget(this);
    this->setCentralWidget(centralWidget);

    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    mainLayout->setSpacing(10);

    // ৩. ডিসপ্লে স্ক্রিন (QLineEdit) তৈরি ও স্টাইল করা
    display = new QLineEdit("0", this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setMaxLength(15);
    display->setStyleSheet(
        "font-size: 42px; "
        "font-weight: bold; "
        "padding: 10px; "
        "background-color: #1c1c1e; "
        "color: white; "
        "border: none; "
        "border-radius: 8px;"
        );
    mainLayout->addWidget(display);

    // ৪. বাটনগুলো গ্রিড আকারে সাজানোর লেআউট
    QGridLayout *gridLayout = new QGridLayout();
    gridLayout->setSpacing(8);

    // ৫ x ৪ গ্রিড বাটন ম্যাপ
    QString buttons[5][4] = {
        {"AC", "+/-", "%", "/"},
        {"7", "8", "9", "*"},
        {"4", "5", "6", "-"},
        {"1", "2", "3", "+"},
        {"0", ".", "", "="} // ০ বাটনটি ডাবল সাইজ নিবে, তাই পরের কলাম খালি
    };

    // বাটন তৈরি ও ডিজাইন লুপ
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 4; ++c) {
            QString text = buttons[r][c];
            if (text.isEmpty()) continue;

            QPushButton *btn = new QPushButton(text, this);
            btn->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

            // iOS স্টাইলের চমৎকার কালার স্কিম
            QString style = "font-size: 20px; font-weight: bold; border-radius: 10px; border: none; min-height: 50px;";
            if (text == "/" || text == "*" || text == "-" || text == "+" || text == "=") {
                style += "background-color: #ff9f0a; color: white;"; // কমলা কালার
            } else if (text == "AC" || text == "+/-" || text == "%") {
                style += "background-color: #a5a5a5; color: black;"; // হালকা গ্রে কালার
            } else {
                style += "background-color: #333333; color: white;"; // ডার্ক গ্রে কালার
            }
            btn->setStyleSheet(style);

            // ০ (Zero) বাটনটির জন্য স্পেশাল কলাম স্প্যান (২ কলাম জুড়ে থাকবে)
            if (text == "0") {
                gridLayout->addWidget(btn, r, c, 1, 2);
                c++; // পাশের কলামটি স্কিপ করার জন্য
            } else {
                gridLayout->addWidget(btn, r, c);
            }

            // ৬. প্রতিটি বাটনের জন্য সঠিক সিগন্যাল-স্লট কানেক্ট করা
            if (text == "AC") {
                connect(btn, &QPushButton::clicked, this, &MainWindow::clearClicked);
            } else if (text == "=") {
                connect(btn, &QPushButton::clicked, this, &MainWindow::equalClicked);
            } else if (text == "+" || text == "-" || text == "*" || text == "/") {
                connect(btn, &QPushButton::clicked, this, &MainWindow::operatorClicked);
            } else if (text == "+/-") {
                connect(btn, &QPushButton::clicked, this, &MainWindow::changeSignClicked);
            } else {
                // সংখ্যা এবং দশমিক চিহ্নের জন্য একই কমন স্লট
                connect(btn, &QPushButton::clicked, this, &MainWindow::digitClicked);
            }
        }
    }

    mainLayout->addLayout(gridLayout);

    // লজিক ভ্যারিয়েবলগুলোর ডিফল্ট ভ্যালু সেট
    firstNum = 0.0;
    currentOp = "";
    waitingForOperand = true;
}

MainWindow::~MainWindow()
{
    delete ui;
}

// About মেনু ক্লিক করলে Qt ডিফল্ট ইনফো দেখাবে
void MainWindow::on_actionAbout_triggered()
{
    QMessageBox::aboutQt(this, "About Qt");
}

// সংখ্যা বাটন ক্লিক করলে যা হবে
void MainWindow::digitClicked()
{
    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    if (!clickedButton) return;

    QString digitValue = clickedButton->text();
    QString displayVal = display->text();

    // দশমিক ডাবল ডট এড়াতে চেক করা
    if (digitValue == "." && displayVal.contains(".")) return;

    // নতুন হিসাবের জন্য স্ক্রিন ক্লিয়ার বা '0' সরিয়ে নতুন লেখা শুরু করা
    if (displayVal == "0" || waitingForOperand) {
        display->setText(digitValue);
        waitingForOperand = false;
    } else {
        display->setText(displayVal + digitValue);
    }
}

// অপারেটর (+, -, *, /) বাটন ক্লিক করলে যা হবে
void MainWindow::operatorClicked()
{
    QPushButton *clickedButton = qobject_cast<QPushButton *>(sender());
    if (!clickedButton) return;

    currentOp = clickedButton->text();
    firstNum = display->text().toDouble();
    waitingForOperand = true; // পরের সংখ্যা টাইপ করা শুরু করলেই স্ক্রিন পরিবর্তন হবে
}

// সমান (=) বাটন ক্লিক করলে হিসাব সম্পন্ন হবে
void MainWindow::equalClicked()
{
    double secondNum = display->text().toDouble();
    double result = 0.0;

    if (currentOp == "+") {
        result = firstNum + secondNum;
    } else if (currentOp == "-") {
        result = firstNum - secondNum;
    } else if (currentOp == "*") {
        result = firstNum * secondNum;
    } else if (currentOp == "/") {
        if (secondNum == 0.0) {
            display->setText("Error"); // ০ দিয়ে ভাগ করলে ইরর দেখাবে
            waitingForOperand = true;
            return;
        }
        result = firstNum / secondNum;
    } else {
        return; // কোনো অপারেটর সিলেক্ট না করা থাকলে কিছু হবে না
    }

    display->setText(QString::number(result));
    waitingForOperand = true;
}

// AC বাটন ক্লিক করলে সব রি-সেট হবে
void MainWindow::clearClicked()
{
    display->setText("0");
    firstNum = 0.0;
    currentOp = "";
    waitingForOperand = true;
}

// সংখ্যাটিকে পজিটিভ থেকে নেগেটিভ বা নেগেটিভ থেকে পজিটিভ করা
void MainWindow::changeSignClicked()
{
    double val = display->text().toDouble();
    val = -1 * val;
    display->setText(QString::number(val));
}