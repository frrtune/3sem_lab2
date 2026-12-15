
#include "histogram_widget.hpp"

#include <QPainter>
#include <QPaintEvent>

#include <algorithm>

HistogramWidget::HistogramWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumHeight(260);
}

void HistogramWidget::SetData(
    const ArraySequence<HistogramBar>& bars
) {
    bars_ = bars;
    update();
}

void HistogramWidget::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), palette().base());
    painter.setPen(palette().text().color());
    if (bars_.GetLength() == 0) {
        painter.drawText(rect(), Qt::AlignCenter, "No data");
        return;
    }
    int left = 85;
    int right = 20;
    int top = 25;
    int bottom = 50;
    int chart_width = width() - left - right;
    int chart_height = height() - top - bottom;
    int base_y = top + chart_height;
    if (chart_width <= 0 || chart_height <= 0) {
        return;
    }
    size_t max_count = 0;
    for (size_t i = 0; i < bars_.GetLength(); i++) {
        max_count = std::max(max_count, bars_.Get(i).count);
    }
    if (max_count == 0) {
        max_count = 1;
    }
    for (int i = 0; i <= 5; i++) {
        double value = static_cast<double>(max_count) * i / 5;
        int y = base_y - chart_height * i / 5;
        painter.setPen(QColor(210, 210, 210));
        painter.drawLine(left, y, left + chart_width, y);
        painter.setPen(palette().text().color());
        painter.drawText(
            QRect(25, y - 10, left - 33, 20),
            Qt::AlignRight | Qt::AlignVCenter,
            QString::number(value, 'f', max_count % 5 == 0 ? 0 : 1)
        );
    }
    double step = static_cast<double>(chart_width) /
                  bars_.GetLength();
    double bar_width = step * 0.75;
    size_t label_step = std::max(
        size_t(1),
        static_cast<size_t>(60.0 / step + 0.999)
    );
    for (size_t i = 0; i < bars_.GetLength(); i++) {
        HistogramBar bar = bars_.Get(i);
        double bar_height = static_cast<double>(bar.count) /
                            max_count * chart_height;
        double x = left + i * step + (step - bar_width) / 2;
        double y = base_y - bar_height;
        painter.fillRect(
            QRectF(x, y, bar_width, bar_height),
            QColor(70, 130, 180)
        );
        painter.setPen(palette().text().color());
        if (step >= 35) {
            painter.drawText(
                QRectF(left + i * step, y - 20, step, 20),
                Qt::AlignCenter,
                QString::number(bar.count)
            );
        }
        if (i % label_step == 0) {
            painter.drawText(
                QRectF(left + i * step + step / 2 - 30,
                       base_y + 5, 60, 25),
                Qt::AlignCenter,
                bar.label
            );
        }
    }
    painter.setPen(palette().text().color());
    painter.drawLine(left, top, left, base_y);
    painter.drawLine(left, base_y, left + chart_width, base_y);
    painter.drawText(
        QRect(left, height() - 20, chart_width, 20),
        Qt::AlignCenter,
        "Age groups"
    );
    painter.save();
    painter.translate(15, top + chart_height / 2);
    painter.rotate(-90);
    painter.drawText(
        QRect(-chart_height / 2, -10, chart_height, 20),
        Qt::AlignCenter,
        "Count"
    );
    painter.restore();
}