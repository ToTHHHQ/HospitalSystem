#include "patientdialog.h"

#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QVBoxLayout>

PatientDialog::PatientDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(QStringLiteral("编辑患者信息"));
    setFixedWidth(420);

    m_idEdit = new QLineEdit(this);
    m_idEdit->setObjectName(QStringLiteral("idEdit"));
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setObjectName(QStringLiteral("nameEdit"));
    m_idCardEdit = new QLineEdit(this);
    m_idCardEdit->setObjectName(QStringLiteral("idCardEdit"));
    m_idCardEdit->setMaxLength(18);
    m_sexCombo = new QComboBox(this);
    m_sexCombo->addItem(QStringLiteral("女"), 0);
    m_sexCombo->addItem(QStringLiteral("男"), 1);
    m_dobEdit = new QDateEdit(QDate(2000, 1, 1), this);
    m_dobEdit->setObjectName(QStringLiteral("dobEdit"));
    m_dobEdit->setDisplayFormat(QStringLiteral("yyyy/MM/dd"));
    m_dobEdit->setCalendarPopup(true);
    m_heightSpin = new QDoubleSpinBox(this);
    m_heightSpin->setObjectName(QStringLiteral("heightSpin"));
    m_heightSpin->setRange(0, 250);
    m_heightSpin->setDecimals(1);
    m_heightSpin->setSuffix(QStringLiteral(" cm"));
    m_weightSpin = new QDoubleSpinBox(this);
    m_weightSpin->setObjectName(QStringLiteral("weightSpin"));
    m_weightSpin->setRange(0, 300);
    m_weightSpin->setDecimals(1);
    m_weightSpin->setSuffix(QStringLiteral(" kg"));
    m_mobileEdit = new QLineEdit(this);
    m_mobileEdit->setObjectName(QStringLiteral("mobileEdit"));
    m_mobileEdit->setMaxLength(11);

    auto *formLayout = new QFormLayout;
    formLayout->setLabelAlignment(Qt::AlignRight);
    formLayout->setHorizontalSpacing(15);
    formLayout->setVerticalSpacing(8);
    formLayout->addRow(QStringLiteral("ID："), m_idEdit);
    formLayout->addRow(QStringLiteral("姓名："), m_nameEdit);
    formLayout->addRow(QStringLiteral("身份证："), m_idCardEdit);
    formLayout->addRow(QStringLiteral("性别："), m_sexCombo);
    formLayout->addRow(QStringLiteral("出生日期："), m_dobEdit);
    formLayout->addRow(QStringLiteral("身高："), m_heightSpin);
    formLayout->addRow(QStringLiteral("体重："), m_weightSpin);
    formLayout->addRow(QStringLiteral("手机号："), m_mobileEdit);

    auto *buttonBox = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    buttonBox->button(QDialogButtonBox::Save)->setText(QStringLiteral("保存"));
    buttonBox->button(QDialogButtonBox::Cancel)->setText(QStringLiteral("取消"));

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 20, 30, 16);
    mainLayout->addLayout(formLayout);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, this, &PatientDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &PatientDialog::reject);
}

void PatientDialog::setRecord(const QSqlRecord &record, bool readOnlyId)
{
    m_record = record;
    m_idEdit->setText(record.value(QStringLiteral("ID")).toString());
    m_idEdit->setReadOnly(readOnlyId);
    m_nameEdit->setText(record.value(QStringLiteral("NAME")).toString());
    m_idCardEdit->setText(record.value(QStringLiteral("ID_CARD")).toString());
    m_sexCombo->setCurrentIndex(m_sexCombo->findData(record.value(QStringLiteral("SEX")).toInt()));

    const QDate dob = QDate::fromString(record.value(QStringLiteral("DOB")).toString(),
                                        QStringLiteral("yyyy-MM-dd"));
    if (dob.isValid())
        m_dobEdit->setDate(dob);
    m_heightSpin->setValue(record.value(QStringLiteral("HEIGHT")).toDouble());
    m_weightSpin->setValue(record.value(QStringLiteral("WEIGHT")).toDouble());
    m_mobileEdit->setText(record.value(QStringLiteral("MOBILEPHONE")).toString());
}

QSqlRecord PatientDialog::record() const
{
    QSqlRecord record = m_record;
    const QDate dob = m_dobEdit->date();

    record.setValue(QStringLiteral("ID"), m_idEdit->text().trimmed());
    record.setValue(QStringLiteral("ID_CARD"), m_idCardEdit->text().trimmed());
    record.setValue(QStringLiteral("NAME"), m_nameEdit->text().trimmed());
    record.setValue(QStringLiteral("SEX"), m_sexCombo->currentData().toInt());
    record.setValue(QStringLiteral("DOB"), dob.toString(QStringLiteral("yyyy-MM-dd")));
    record.setValue(QStringLiteral("HEIGHT"), m_heightSpin->value());
    record.setValue(QStringLiteral("WEIGHT"), m_weightSpin->value());
    record.setValue(QStringLiteral("MOBILEPHONE"), m_mobileEdit->text().trimmed());
    record.setValue(QStringLiteral("AGE"), dob.isValid()
                                             ? dob.daysTo(QDate::currentDate()) / 365
                                             : 0);
    return record;
}

void PatientDialog::accept()
{
    if (validateInput())
        QDialog::accept();
}

bool PatientDialog::validateInput()
{
    const QString id = m_idEdit->text().trimmed();
    const QString name = m_nameEdit->text().trimmed();
    const QString idCard = m_idCardEdit->text().trimmed();
    const QString mobile = m_mobileEdit->text().trimmed();

    if (id.isEmpty() || name.isEmpty() || idCard.isEmpty() || mobile.isEmpty()) {
        QMessageBox::warning(this, QStringLiteral("输入不完整"),
                             QStringLiteral("ID、姓名、身份证和手机号为必填项！"));
        return false;
    }
    if (!QRegularExpression(QStringLiteral("^[0-9]{17}[0-9Xx]$")).match(idCard).hasMatch()) {
        QMessageBox::warning(this, QStringLiteral("格式错误"),
                             QStringLiteral("身份证号必须为18位数字（末位可为X）！"));
        return false;
    }
    if (!QRegularExpression(QStringLiteral("^1[3-9][0-9]{9}$")).match(mobile).hasMatch()) {
        QMessageBox::warning(this, QStringLiteral("格式错误"),
                             QStringLiteral("手机号必须为11位有效号码！"));
        return false;
    }
    return true;
}


