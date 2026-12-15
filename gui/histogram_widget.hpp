#pragma once

#include <QWidget>
#include <QString>

#include "../containers/array_sequence/array_sequence.hpp"

struct HistogramBar {
    QString label;
    size_t count;
};

class HistogramWidget : public QWidget {
private:
    ArraySequence<HistogramBar> bars_;

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    explicit HistogramWidget(QWidget* parent = nullptr);

    void SetData(const ArraySequence<HistogramBar>& bars);
};