#include "LoginWindow.h"

#include "AuthService.h"
#include "ui_Login.h"

LoginWindow::LoginWindow(AuthService& authService, QWidget* parent)
    : QDialog(parent), authService(authService), ui(new Ui::LoginWindow) {
  ui->setupUi(this);

  ui->labelError->clear();

  connect(ui->pushButtonLogin, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
  connect(ui->lineEditPassword, &QLineEdit::returnPressed, this, &LoginWindow::onLoginClicked);
}

void LoginWindow::onLoginClicked() {
  const QString username = ui->lineEditLogin->text().trimmed();
  const QString password = ui->lineEditPassword->text();

  const AuthResult result = authService.login(username, password);

  if (!result.ok) {
    ui->labelError->setText(authService.parseError(result.error));
    return;
  }

  ui->labelError->clear();
  ui->lineEditPassword->clear();

  emit loginSucceeded();
}

LoginWindow::~LoginWindow() { delete ui; }
