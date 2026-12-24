#include "LoginWindow.h"

#include "AuthService.h"
#include "ui_Login.h"

LoginWindow::LoginWindow(AuthService& authService, QWidget* parent)
    : QDialog(parent), ui(new Ui::LoginWindow), authService(authService) {
  ui->setupUi(this);

  ui->labelError->clear();

  connect(ui->pushButtonLogin, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
  connect(ui->lineEditPassword, &QLineEdit::returnPressed, this, &LoginWindow::onLoginClicked);
  connect(ui->pushButtonRegister, &QPushButton::clicked, this, &LoginWindow::onRegisterClicked);
  connect(ui->toolButtonTogglePassword, &QToolButton::toggled, this,
          &LoginWindow::onTogglePasswordClicked);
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

void LoginWindow::onRegisterClicked() {
  ui->labelError->clear();
  emit registerRequested();
}

void LoginWindow::onTogglePasswordClicked(bool checked) {
  ui->lineEditPassword->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
}

LoginWindow::~LoginWindow() { delete ui; }
