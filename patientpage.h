#ifndef PATIENTPAGE_H
#define PATIENTPAGE_H

#include <QSqlDatabase>
#include <QSqlTableModel>
#include <QVariant>
#include <QWidget>

class QLabel;
class QLineEdit;
class QSqlTableModel;
class QTableView;

class PatientModel : public QSqlTableModel
{
    Q_OBJECT

public:
    PatientModel(QObject *parent, const QSqlDatabase &database);

    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex &index, const QVariant &value, int role = Qt::EditRole) override;
};

class PatientPage : public QWidget
{
    Q_OBJECT

public:
    explicit PatientPage(QWidget *parent = nullptr);

public slots:
    void refresh();

private slots:
    void doSearch();
    void addPatient();
    void editPatient();
    void deletePatient();

private:
    void updateStatusText(const QString &hint = QString());
    bool idExists(const QString &id) const;

    PatientModel *m_model = nullptr;
    QTableView *m_table = nullptr;
    QLineEdit *m_searchEdit = nullptr;
    QLabel *m_statusLabel = nullptr;
};

#endif


