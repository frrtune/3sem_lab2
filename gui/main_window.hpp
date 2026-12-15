#pragma once

#include <QMainWindow>
#include <QSpinBox>
#include <QComboBox>
#include <QTableWidget>
#include <QLabel>
#include "histogram_widget.hpp"
#include "../src/benchmark.hpp"
#include "benchmark_widget.hpp"

class MainWindow : public QMainWindow {
private:
    QSpinBox* people_count_;
    QSpinBox* min_age_;
    QSpinBox* max_age_;
    QSpinBox* group_width_;
    QComboBox* dictionary_type_;
    QComboBox* generation_order_;
    QTableWidget* statistics_table_;
    QLabel* status_label_;

    QComboBox* experiment_type_;
    QSpinBox* repeats_;
    QTableWidget* benchmark_table_;
    QLabel* benchmark_status_;

    BenchmarkWidget* benchmark_widget_;

    void RunBenchmark();

    QWidget* CreateHistogramTab();
    QWidget* CreateBenchmarkTab();

    HistogramWidget* histogram_widget_;

    void BuildHistogram();

public:
    explicit MainWindow(QWidget* parent = nullptr);
};