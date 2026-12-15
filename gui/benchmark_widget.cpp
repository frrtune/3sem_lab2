#include "benchmark_widget.hpp"

#include <QPainter>
#include <QPaintEvent>
#include <algorithm>
#include <cmath>

BenchmarkWidget::BenchmarkWidget(QWidget* parent)
    : QWidget(parent) {
    setMinimumHeight(300);
}

void BenchmarkWidget::SetData(
    const ArraySequence<ExperimentResult>& results,
    ExperimentType type
) {
    results_ = results;
    type_ = type;
    update();
}

QString BenchmarkWidget::GetLabel(
    const ExperimentResult& result
) const {
    switch (type_) {
        case ExperimentType::PeopleCount:
            return QString::number(result.people_count);
        case ExperimentType::GroupCount:
            return QString::number(result.group_count);
        case ExperimentType::InsertionOrder:
            switch (result.order) {
                case GenerationOrder::Random:
                    return "Random";
                case GenerationOrder::Ascending:
                    return "Ascending";
                case GenerationOrder::Descending:
                    return "Descending";
            }
    }
    return "";
}

void BenchmarkWidget::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), palette().base());
    painter.setPen(palette().text().color());
    if (results_.GetLength() == 0) {
        painter.drawText(rect(), Qt::AlignCenter, "No data");
        return;
    }
    int left = 85;
    int right = 30;
    int top = 50;
    int bottom = 60;
    int chart_width = width() - left - right;
    int chart_height = height() - top - bottom;
    int base_y = top + chart_height;
    if (chart_width <= 0 || chart_height <= 0) {
        return;
    }
    QColor colors[] = {
        QColor(70, 130, 180),
        QColor(220, 100, 70),
        QColor(60, 160, 110)
    };
    QString names[] = {
        "Sequential",
        "BST",
        "RBTree"
    };
    double max_time = 0.0;
    for (size_t i = 0; i < results_.GetLength(); i++) {
        ExperimentResult result = results_.Get(i);
        max_time = std::max({
            max_time,
            result.sequential.time_ms,
            result.tree.time_ms,
            result.rb_tree.time_ms
        });
    }
    max_time = std::max(max_time, 0.001);
    double raw_step = max_time / 5;
    double magnitude = std::pow(
        10.0, std::floor(std::log10(raw_step))
    );
    double tick_step = std::ceil(raw_step / magnitude) * magnitude;
    max_time = tick_step * 5;
    for (int i = 0; i <= 5; i++) {
        int y = base_y - chart_height * i / 5;
        painter.setPen(QColor(210, 210, 210));
        painter.drawLine(left, y, left + chart_width, y);
        painter.setPen(palette().text().color());
        painter.drawText(
            QRect(25, y - 10, left - 33, 20),
            Qt::AlignRight | Qt::AlignVCenter,
            QString::number(tick_step * i, 'g', 4)
        );
    }
    double step = static_cast<double>(chart_width) /
                  results_.GetLength();
    double bar_width = step * 0.22;
    for (size_t i = 0; i < results_.GetLength(); i++) {
        ExperimentResult result = results_.Get(i);
        double times[] = {
            result.sequential.time_ms,
            result.tree.time_ms,
            result.rb_tree.time_ms
        };
        double center = left + (i + 0.5) * step;
        for (size_t j = 0; j < 3; j++) {
            double bar_height = times[j] / max_time * chart_height;
            double x = center +
                (static_cast<double>(j) - 1.5) * bar_width;
            painter.fillRect(
                QRectF(x, base_y - bar_height,
                       bar_width, bar_height),
                colors[j]
            );
        }
        painter.setPen(palette().text().color());
        painter.drawText(
            QRectF(center - step / 2, base_y + 5, step, 25),
            Qt::AlignCenter,
            GetLabel(result)
        );
    }
    painter.setPen(palette().text().color());
    painter.drawLine(left, top, left, base_y);
    painter.drawLine(left, base_y, left + chart_width, base_y);
    QString axis_label;
    switch (type_) {
        case ExperimentType::PeopleCount:
            axis_label = "Number of people";
            break;
        case ExperimentType::GroupCount:
            axis_label = "Number of groups";
            break;
        case ExperimentType::InsertionOrder:
            axis_label = "Insertion order";
            break;
    }
    painter.drawText(
        QRect(left, height() - 25, chart_width, 25),
        Qt::AlignCenter,
        axis_label
    );
    painter.save();
    painter.translate(15, top + chart_height / 2);
    painter.rotate(-90);
    painter.drawText(
        QRect(-chart_height / 2, -10, chart_height, 20),
        Qt::AlignCenter,
        "Time (ms)"
    );
    painter.restore();
    int legend_x = left;
    for (size_t i = 0; i < 3; i++) {
        painter.fillRect(
            QRect(legend_x, 15, 15, 15),
            colors[i]
        );
        painter.setPen(palette().text().color());
        painter.drawText(
            QRect(legend_x + 22, 10, 100, 25),
            Qt::AlignLeft | Qt::AlignVCenter,
            names[i]
        );
        legend_x += 130;
    }
}