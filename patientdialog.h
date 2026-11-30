#ifndef PATIENTDIALOG_H
#define PATIENTDIALOG_H

#include <QDialog>
#include <QSqlRecord>

class QComboBox;
class QDateEdit;
class QDoubleSpinBox;
class QLineEdit;

class PatientDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PatientDialog(QWidget *parent = nullptr);

    void setRecord(const QSqlRecord &record, bool readOnlyId = true);
    QSqlRecord record() const;

protected:
    void accept() override;

private:
    bool validateInput();

    QSqlRecord m_record;
    QLineEdit *m_idEdit = nullptr;
    QLineEdit *m_nameEdit = nullptr;
    QLineEdit *m_idCardEdit = nullptr;
    QComboBox *m_sexCombo = nullptr;
    QDateEdit *m_dobEdit = nullptr;
    QDoubleSpinBox *m_heightSpin = nullptr;
    QDoubleSpinBox *m_weightSpin = nullptr;
    QLineEdit *m_mobileEdit = nullptr;
};

#endif
