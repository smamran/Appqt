#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    // মেনুবারের About অপশনটির জন্য
    void on_actionAbout_triggered();

    // ক্যালকুলেটরের বিভিন্ন বাটন ক্লিক হ্যান্ডেল করার জন্য স্লট
    void digitClicked();          // ০-৯ এবং দশমিক (.) বাটনের জন্য
    void operatorClicked();       // +, -, *, / বাটনের জন্য
    void equalClicked();          // সমান (=) বাটনের জন্য
    void clearClicked();          // AC বাটনের জন্য (সব মুছে ফেলার জন্য)
    void changeSignClicked();     // +/- বাটনের জন্য (পজিটিভ/নেগেটিভ সাইন বদলানো)

private:
    Ui::MainWindow *ui;
    QLineEdit *display;           // হিসাবের স্ক্রিন বা ডিসপ্লে দেখানোর উইজেট

    // হিসাবের লজিক মনে রাখার জন্য কিছু ভ্যারিয়েবল
    double firstNum;              // প্রথম সংখ্যাটি সেভ রাখার জন্য
    QString currentOp;            // কোন অপারেটর (+, -, *, /) ক্লিক করা হয়েছে তা মনে রাখার জন্য
    bool waitingForOperand;       // নতুন সংখ্যা টাইপ করা শুরু হচ্ছে কিনা তা ট্র্যাক করার জন্য
};
#endif // MAINWINDOW_H