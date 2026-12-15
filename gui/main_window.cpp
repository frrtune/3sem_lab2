
#include "main_window.hpp"

#include "../src/age_histogram.hpp"
#include "../src/person_generator.hpp"
#include "../dictionary/sequential_dictionary.hpp"
#include "../dictionary/tree_dictionary.hpp"
#include "../dictionary/rb_tree_dictionary.hpp"

#include <QTabWidget>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QHeaderView>
#include <QMessageBox>
#include <QGroupBox>

#include <memory>
#include <algorithm>
#include <exception>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {
    setWindowTitle("Age Histogram");
    resize(1000, 750);
    QTabWidget* tabs = new QTabWidget(this);
    tabs->addTab(CreateHistogramTab(), "Histogram");
    tabs->addTab(CreateBenchmarkTab(), "Benchmarks");
    setCentralWidget(tabs);
}

QWidget* MainWindow::CreateHistogramTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);
    QGroupBox* settings = new QGroupBox("Generation parameters");
    QFormLayout* form = new QFormLayout(settings);
    people_count_ = new QSpinBox();
    people_count_->setRange(1, 1000000);
    people_count_->setValue(10000);
    min_age_ = new QSpinBox();
    min_age_->setRange(0, 120);
    min_age_->setValue(18);
    max_age_ = new QSpinBox();
    max_age_->setRange(0, 120);
    max_age_->setValue(60);
    group_width_ = new QSpinBox();
    group_width_->setRange(1, 121);
    group_width_->setValue(10);
    dictionary_type_ = new QComboBox();
    dictionary_type_->addItem("SequentialDictionary");
    dictionary_type_->addItem("TreeDictionary");
    dictionary_type_->addItem("RBTreeDictionary");
    generation_order_ = new QComboBox();
    generation_order_->addItem("Random");
    generation_order_->addItem("Ascending");
    generation_order_->addItem("Descending");
    form->addRow("Number of people:", people_count_);
    form->addRow("Minimum age:", min_age_);
    form->addRow("Maximum age:", max_age_);
    form->addRow("Group width:", group_width_);
    form->addRow("Dictionary:", dictionary_type_);
    form->addRow("Generation order:", generation_order_);
    QPushButton* build_button = new QPushButton("Build histogram");
    histogram_widget_ = new HistogramWidget();
    statistics_table_ = new QTableWidget();
    statistics_table_->setColumnCount(6);
    statistics_table_->setHorizontalHeaderLabels({
        "Age group", "Count", "Sum", "Min", "Max", "Mean"
    });
    statistics_table_->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );
    statistics_table_->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );
    status_label_ = new QLabel("Histogram has not been built");
    layout->addWidget(settings);
    layout->addWidget(build_button);
    layout->addWidget(histogram_widget_, 1);
    layout->addWidget(statistics_table_, 1);
    layout->addWidget(status_label_);
    connect(
        build_button,
        &QPushButton::clicked,
        this,
        &MainWindow::BuildHistogram
    );
    return tab;
}


QWidget* MainWindow::CreateBenchmarkTab() {
    benchmark_widget_ = new BenchmarkWidget();
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);
    QGroupBox* settings = new QGroupBox("Experiment parameters");
    QFormLayout* form = new QFormLayout(settings);
    experiment_type_ = new QComboBox();
    experiment_type_->addItem("Dependence on people count");
    experiment_type_->addItem("Dependence on group count");
    experiment_type_->addItem("Dependence on insertion order");
    repeats_ = new QSpinBox();
    repeats_->setRange(1, 100);
    repeats_->setValue(5);
    form->addRow("Experiment:", experiment_type_);
    form->addRow("Repeats:", repeats_);
    QPushButton* run_button = new QPushButton("Run benchmark");
    benchmark_table_ = new QTableWidget();
    benchmark_table_->setColumnCount(8);
    benchmark_table_->setHorizontalHeaderLabels({
        "People",
        "Groups",
        "Order",
        "Sequential (ms)",
        "BST (ms)",
        "RBTree (ms)",
        "BST height",
        "RBTree height"
    });
    benchmark_table_->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );
    benchmark_table_->setEditTriggers(
        QAbstractItemView::NoEditTriggers
    );
    benchmark_status_ = new QLabel("Benchmark has not been run");
    layout->addWidget(settings);
    layout->addWidget(run_button);
    layout->addWidget(benchmark_widget_, 2);
    layout->addWidget(benchmark_table_, 1);
    layout->addWidget(benchmark_status_);
    connect(
        run_button,
        &QPushButton::clicked,
        this,
        &MainWindow::RunBenchmark
    );
    return tab;
}


void MainWindow::BuildHistogram() {
    try {
        size_t count = people_count_->value();
        int min_age = min_age_->value();
        int max_age = max_age_->value();
        int width = group_width_->value();
        GenerationOrder order = static_cast<GenerationOrder>(
            generation_order_->currentIndex()
        );
        AgeGrouping grouping(min_age, max_age, width);
        PersonGenerator generator;
        ArraySequence<Person> people = generator.Generate(
            count, min_age, max_age, order
        );
        std::unique_ptr<IDictionary<size_t, GroupStatistics>> dictionary;
        switch (dictionary_type_->currentIndex()) {
            case 0:
                dictionary = std::make_unique<
                    SequentialDictionary<size_t, GroupStatistics>
                >();
                break;
            case 1:
                dictionary = std::make_unique<
                    TreeDictionary<size_t, GroupStatistics>
                >();
                break;
            case 2:
                dictionary = std::make_unique<
                    RBTreeDictionary<size_t, GroupStatistics>
                >();
                break;
            default:
                return;
        }
        AgeHistogram histogram(grouping, *dictionary);
        for (size_t i = 0; i < people.GetLength(); i++) {
            histogram.AddPerson(people.Get(i));
        }
        statistics_table_->setRowCount(
            static_cast<int>(histogram.GetGroupCount())
        );
        ArraySequence<HistogramBar> bars;
        for (size_t i = 0; i < histogram.GetGroupCount(); i++) {
            int row = static_cast<int>(i);
            int lower = min_age + row * width;
            int upper = std::min(lower + width - 1, max_age);
            const GroupStatistics* statistics =
                histogram.GetStatistics(i);
            QString group = QString("%1 - %2")
                .arg(lower)
                .arg(upper);
            bars.PushBack({
                group,
                statistics ? statistics->GetCount() : 0
            });
            statistics_table_->setItem(
                row, 0, new QTableWidgetItem(group)
            );
            statistics_table_->setItem(
                row, 1, new QTableWidgetItem(
                    QString::number(statistics ? statistics->GetCount() : 0)
                )
            );
            statistics_table_->setItem(
                row, 2, new QTableWidgetItem(
                    QString::number(statistics ? statistics->GetSum() : 0)
                )
            );
            statistics_table_->setItem(
                row, 3, new QTableWidgetItem(
                    statistics && statistics->GetMin().has_value()
                        ? QString::number(statistics->GetMin().value())
                        : "-"
                )
            );
            statistics_table_->setItem(
                row, 4, new QTableWidgetItem(
                    statistics && statistics->GetMax().has_value()
                        ? QString::number(statistics->GetMax().value())
                        : "-"
                )
            );
            statistics_table_->setItem(
                row, 5, new QTableWidgetItem(
                    statistics && statistics->GetMean().has_value()
                        ? QString::number(statistics->GetMean().value(), 'f', 2)
                        : "-"
                )
            );
        }
        histogram_widget_->SetData(bars);
        status_label_->setText(
            QString("People: %1 | Groups: %2 | Dictionary: %3")
                .arg(count)
                .arg(histogram.GetGroupCount())
                .arg(QString::fromStdString(dictionary->GetName()))
        );
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Error", error.what());
    }
}


void MainWindow::RunBenchmark() {
    try {
        ExperimentType type = static_cast<ExperimentType>(
            experiment_type_->currentIndex()
        );
        Benchmark benchmark;
        ArraySequence<ExperimentResult> results =
            benchmark.RunExperiment(type, repeats_->value());
        benchmark_table_->setRowCount(
            static_cast<int>(results.GetLength())
        );
        for (size_t i = 0; i < results.GetLength(); i++) {
            ExperimentResult result = results.Get(i);
            int row = static_cast<int>(i);
            QString order;
            switch (result.order) {
                case GenerationOrder::Random:
                    order = "Random";
                    break;
                case GenerationOrder::Ascending:
                    order = "Ascending";
                    break;
                case GenerationOrder::Descending:
                    order = "Descending";
                    break;
            }
            benchmark_table_->setItem(
                row, 0, new QTableWidgetItem(
                    QString::number(result.people_count)
                )
            );
            benchmark_table_->setItem(
                row, 1, new QTableWidgetItem(
                    QString::number(result.group_count)
                )
            );
            benchmark_table_->setItem(
                row, 2, new QTableWidgetItem(order)
            );
            benchmark_table_->setItem(
                row, 3, new QTableWidgetItem(
                    QString::number(result.sequential.time_ms, 'f', 3)
                )
            );
            benchmark_table_->setItem(
                row, 4, new QTableWidgetItem(
                    QString::number(result.tree.time_ms, 'f', 3)
                )
            );
            benchmark_table_->setItem(
                row, 5, new QTableWidgetItem(
                    QString::number(result.rb_tree.time_ms, 'f', 3)
                )
            );
            benchmark_table_->setItem(
                row, 6, new QTableWidgetItem(
                    QString::number(result.tree.height)
                )
            );
            benchmark_table_->setItem(
                row, 7, new QTableWidgetItem(
                    QString::number(result.rb_tree.height)
                )
            );
        }
        benchmark_widget_->SetData(results, type);
        benchmark_status_->setText(
            QString("Benchmark completed | Repeats: %1")
                .arg(repeats_->value())
        );
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Error", error.what());
    }
}