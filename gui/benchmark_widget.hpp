#pragma once

#include <QWidget>
#include "../src/benchmark.hpp"

class BenchmarkWidget : public QWidget {
private:
    ArraySequence<ExperimentResult> results_;
    ExperimentType type_ = ExperimentType::PeopleCount;

    QString GetLabel(const ExperimentResult& result) const;

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    explicit BenchmarkWidget(QWidget* parent = nullptr);

    void SetData(
        const ArraySequence<ExperimentResult>& results,
        ExperimentType type
    );
};