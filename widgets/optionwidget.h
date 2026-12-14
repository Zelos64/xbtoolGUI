#ifndef OPTIONWIDGET_H
#define OPTIONWIDGET_H

#include <QWidget>

struct AppState;

class OptionWidget : public QWidget
{
    Q_OBJECT

public:
    explicit OptionWidget(QWidget *parent = nullptr);

    static OptionWidget *SelectArchive(AppState *state, QWidget *parent = nullptr);
    static OptionWidget *SelectBDAT(AppState *state, QWidget *parent = nullptr);
    static OptionWidget *SelectInput(AppState *state, QWidget *parent = nullptr);
    static OptionWidget *SelectOutput(AppState *state, QWidget *parent = nullptr);
    static OptionWidget *SelectFilter(AppState *state, QWidget *parent = nullptr);

};

#endif // OPTIONWIDGET_H
