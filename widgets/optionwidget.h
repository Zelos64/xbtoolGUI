#ifndef OPTIONWIDGET_H
#define OPTIONWIDGET_H

#include <QWidget>

class OptionWidget : public QWidget
{
    Q_OBJECT

public:
    explicit OptionWidget(QWidget *parent = nullptr);

    static OptionWidget *SelectArchive(QWidget * parent = nullptr);
    static OptionWidget *SelectBDAT(QWidget * parent = nullptr);
    static OptionWidget *SelectInput(QWidget * parent = nullptr);
    static OptionWidget *SelectOutput(QWidget * parent = nullptr);
    static OptionWidget *SelectFilter(QWidget * parent = nullptr);

};

#endif // OPTIONWIDGET_H
