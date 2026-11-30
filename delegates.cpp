#include "delegates.h"

#include <QComboBox>
#include <QDoubleSpinBox>

SexDelegate::SexDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

QWidget *SexDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                   const QModelIndex &index) const
{
    Q_UNUSED(option)
    Q_UNUSED(index)
    auto *editor = new QComboBox(parent);
    editor->addItem(QStringLiteral("女"), 0);
    editor->addItem(QStringLiteral("男"), 1);
    return editor;
}

void SexDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (!combo)
        return;
    combo->setCurrentIndex(combo->findData(index.data(Qt::EditRole).toInt()));
}

void SexDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                               const QModelIndex &index) const
{
    auto *combo = qobject_cast<QComboBox *>(editor);
    if (!combo)
        return;
    model->setData(index, combo->currentData(), Qt::EditRole);
}

NumberDelegate::NumberDelegate(double minimum, double maximum, QObject *parent)
    : QStyledItemDelegate(parent),
      m_minimum(minimum),
      m_maximum(maximum)
{
}

QWidget *NumberDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                      const QModelIndex &index) const
{
    Q_UNUSED(option)
    Q_UNUSED(index)
    auto *editor = new QDoubleSpinBox(parent);
    editor->setRange(m_minimum, m_maximum);
    editor->setDecimals(1);
    return editor;
}

void NumberDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    auto *spin = qobject_cast<QDoubleSpinBox *>(editor);
    if (!spin)
        return;
    spin->setValue(index.data(Qt::EditRole).toDouble());
}

void NumberDelegate::setModelData(QWidget *editor, QAbstractItemModel *model,
                                  const QModelIndex &index) const
{
    auto *spin = qobject_cast<QDoubleSpinBox *>(editor);
    if (!spin)
        return;
    model->setData(index, spin->value(), Qt::EditRole);
}
