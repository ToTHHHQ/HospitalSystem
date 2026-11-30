#include "patientpage.h"

#include "dbmanager.h"
#include "delegates.h"
#include "patientdialog.h"

PatientModel::PatientModel(QObject *parent, const QSqlDatabase &database)
    : QSqlTableModel(parent, database)
{
}

QVariant PatientModel::data(const QModelIndex &index, int role) const
{
    if (role == Qt::DisplayRole && index.column() == 3) {
        const int sex = QSqlTableModel::data(index, Qt::EditRole).toInt();
        return sex == 1 ? QStringLiteral("男") : QStringLiteral("女");
    }
    return QSqlTableModel::data(index, role);
}

bool PatientModel::setData(const QModelIndex &index, const QVariant &value, int role)
{
    if (index.column() == 3 && role == Qt::EditRole && value.typeId() == QMetaType::QString) {
        const int sex = value.toString() == QStringLiteral("男") ? 1 : 0;
        return QSqlTableModel::setData(index, sex, role);
    }
    return QSqlTableModel::setData(index, value, role);
}

#include <QDateTime>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlTableModel>
#include <QTableView>
#include <QVBoxLayout>
#include <QVariant>

PatientPage::PatientPage(QWidget *parent)
    : QWidget(parent)
{
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setObjectName(QStringLiteral("searchEdit"));
    m_searchEdit->setPlaceholderText(QStringLiteral("按姓名或身份证号查询"));
    m_searchEdit->setMinimumWidth(240);

    auto *searchButton = new QPushButton(QStringLiteral("查找"), this);
    auto *addButton = new QPushButton(QStringLiteral("添加"), this);
    auto *deleteButton = new QPushButton(QStringLiteral("删除"), this);
    auto *editButton = new QPushButton(QStringLiteral("修改"), this);
    for (QPushButton *button : {searchButton, addButton, deleteButton, editButton})
        button->setMinimumSize(80, 30);

    auto *toolLayout = new QHBoxLayout;
    toolLayout->addWidget(m_searchEdit);
    toolLayout->addWidget(searchButton);
    toolLayout->addStretch();
    toolLayout->addWidget(addButton);
    toolLayout->addWidget(deleteButton);
    toolLayout->addWidget(editButton);

    m_model = new PatientModel(this, DbManager::instance().database());
    m_model->setTable(QStringLiteral("Patient"));
    m_model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    m_model->select();

    m_model->setHeaderData(0, Qt::Horizontal, QStringLiteral("ID"));
    m_model->setHeaderData(1, Qt::Horizontal, QStringLiteral("身份证"));
    m_model->setHeaderData(2, Qt::Horizontal, QStringLiteral("姓名"));
    m_model->setHeaderData(3, Qt::Horizontal, QStringLiteral("性别"));
    m_model->setHeaderData(4, Qt::Horizontal, QStringLiteral("出生日期"));
    m_model->setHeaderData(5, Qt::Horizontal, QStringLiteral("身高(cm)"));
    m_model->setHeaderData(6, Qt::Horizontal, QStringLiteral("体重(kg)"));
    m_model->setHeaderData(7, Qt::Horizontal, QStringLiteral("手机号"));
    m_model->setHeaderData(8, Qt::Horizontal, QStringLiteral("年龄"));

    m_table = new QTableView(this);
    m_table->setModel(m_model);
    m_table->setItemDelegateForColumn(3, new SexDelegate(this));
    m_table->setItemDelegateForColumn(5, new NumberDelegate(0, 250, this));
    m_table->setItemDelegateForColumn(6, new NumberDelegate(0, 300, this));
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_table->verticalHeader()->setVisible(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->setAlternatingRowColors(true);
    m_table->setColumnWidth(0, 70);
    m_table->setColumnWidth(1, 165);
    m_table->setColumnWidth(2, 80);
    m_table->setColumnWidth(3, 60);
    m_table->setColumnWidth(4, 100);
    m_table->setColumnWidth(5, 90);
    m_table->setColumnWidth(6, 90);
    m_table->setColumnWidth(7, 125);
    m_table->hideColumn(8);
    m_table->hideColumn(9);
    m_table->setMinimumHeight(360);

    m_statusLabel = new QLabel(this);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 8);
    mainLayout->addLayout(toolLayout);
    mainLayout->addWidget(m_table);
    mainLayout->addWidget(m_statusLabel);

    connect(searchButton, &QPushButton::clicked, this, &PatientPage::doSearch);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &PatientPage::doSearch);
    connect(addButton, &QPushButton::clicked, this, &PatientPage::addPatient);
    connect(deleteButton, &QPushButton::clicked, this, &PatientPage::deletePatient);
    connect(editButton, &QPushButton::clicked, this, &PatientPage::editPatient);

    updateStatusText();
}

void PatientPage::refresh()
{
    m_model->select();
    updateStatusText();
}

void PatientPage::doSearch()
{
    const QString keyword = m_searchEdit->text().trimmed();
    if (keyword.isEmpty()) {
        m_model->setFilter(QString());
        m_model->select();
        updateStatusText();
        return;
    }

    QString escaped = keyword;
    escaped.replace(QLatin1Char('\''), QLatin1String("''"));
    m_model->setFilter(QStringLiteral("NAME LIKE '%") + escaped + QStringLiteral("%' OR ID_CARD LIKE '%") + escaped + QStringLiteral("%'"));
    m_model->select();

    if (m_model->rowCount() == 0)
        updateStatusText(QStringLiteral("查询无结果：没有匹配“%1”的患者记录").arg(keyword));
    else
        updateStatusText(QStringLiteral("查询完成：匹配“%1”的记录共 %2 条")
                             .arg(keyword).arg(m_model->rowCount()));
}

void PatientPage::addPatient()
{
    QSqlRecord record = m_model->record();
    record.setValue(QStringLiteral("AGE"), 0);
    record.setValue(QStringLiteral("CREATEDTIMESTAMP"),
                    QDateTime::currentDateTime().toString(QStringLiteral("yyyy-MM-dd HH:mm:ss")));

    PatientDialog dialog(this);
    dialog.setRecord(record, false);
    if (dialog.exec() != QDialog::Accepted)
        return;

    const QSqlRecord newRecord = dialog.record();
    if (idExists(newRecord.value(QStringLiteral("ID")).toString())) {
        QMessageBox::warning(this, QStringLiteral("添加失败"),
                             QStringLiteral("ID 已存在，请更换后再保存！"));
        return;
    }

    if (!m_model->insertRecord(-1, newRecord)) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), m_model->lastError().text());
        return;
    }
    if (!m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("添加失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }

    m_model->select();
    updateStatusText(QStringLiteral("已添加患者：%1").arg(newRecord.value(QStringLiteral("NAME")).toString()));
}

void PatientPage::editPatient()
{
    const QModelIndex current = m_table->currentIndex();
    if (!current.isValid()) {
        QMessageBox::information(this, QStringLiteral("修改"), QStringLiteral("请先在列表中选择要修改的患者！"));
        return;
    }

    const int row = current.row();
    PatientDialog dialog(this);
    dialog.setRecord(m_model->record(row));
    if (dialog.exec() != QDialog::Accepted)
        return;

    const QSqlRecord updated = dialog.record();
    const QSqlRecord currentRecord = m_model->record(row);
    for (int column = 1; column < m_model->columnCount(); ++column) {
        const QString field = currentRecord.fieldName(column);
        m_model->setData(m_model->index(row, column), updated.value(field));
    }

    if (!m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("修改失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }

    m_model->select();
    updateStatusText(QStringLiteral("已修改患者：%1").arg(updated.value(QStringLiteral("NAME")).toString()));
}

void PatientPage::deletePatient()
{
    const QModelIndex current = m_table->currentIndex();
    if (!current.isValid()) {
        QMessageBox::information(this, QStringLiteral("删除"), QStringLiteral("请先在列表中选择要删除的患者！"));
        return;
    }

    const int row = current.row();
    const QString name = m_model->record(row).value(QStringLiteral("NAME")).toString();
    const QString id = m_model->record(row).value(QStringLiteral("ID")).toString();

    const QMessageBox::StandardButton answer = QMessageBox::question(
        this, QStringLiteral("删除确认"),
        QStringLiteral("确定删除患者“%1”（ID：%2）的记录吗？删除后不可恢复。").arg(name, id),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::No);
    if (answer != QMessageBox::Yes)
        return;

    m_model->removeRow(row);
    if (!m_model->submitAll()) {
        QMessageBox::critical(this, QStringLiteral("删除失败"), m_model->lastError().text());
        m_model->revertAll();
        return;
    }

    m_model->select();
    updateStatusText(QStringLiteral("已删除患者：%1（ID：%2）").arg(name, id));
}

void PatientPage::updateStatusText(const QString &hint)
{
    if (!hint.isEmpty()) {
        m_statusLabel->setText(hint);
        return;
    }
    m_statusLabel->setText(QStringLiteral("当前共 %1 条患者记录").arg(m_model->rowCount()));
}

bool PatientPage::idExists(const QString &id) const
{
    QSqlQuery query(DbManager::instance().database());
    query.prepare(QStringLiteral("SELECT COUNT(*) FROM Patient WHERE ID = ?"));
    query.addBindValue(id);
    if (!query.exec() || !query.next())
        return false;
    return query.value(0).toInt() > 0;
}



