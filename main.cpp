#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "graphmodel.h"
#include "cpu.h"
#include "rammodel.h"
#include "programdatabase.h"
#include "dataformatter.h"
#include "AppTypes.h"
#include <QQmlContext>
void setupTestWires(GraphModel *graph);

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    qmlRegisterUncreatableMetaObject(
        AppTypes::staticMetaObject,
        "com.mycpu.types",
        1, 0,
        "AppTypes",
        "Access to enums only"
    );
    ProgramDatabase *db{new ProgramDatabase(&app)};
    RamModel *ram{ new RamModel{&app}};
    DataFormatter *dataFormatter {new DataFormatter};

    db->saveProgram("Jump Test", "Test of JMP, EQ, GT, LT with memory hopping", ram);
    ram->clear();

    // ram->setDataInCell(0, 0b10011111, AppTypes::DisplayDataModes::ASM);
    // ram->setDataInCell(1, 0b11101001, AppTypes::DisplayDataModes::ASM);
    // ram->setDataInCell(2, 0xEA, AppTypes::DisplayDataModes::ASM);
    // ram->setDataInCell(3, 0xEF, AppTypes::DisplayDataModes::ASM);
    // // ram->setDataInCell(0, 0xAF, AppTypes::DisplayDataModes::ASM);
    // // ram->setDataInCell(2, 0x9F, AppTypes::DisplayDataModes::ASM);
    // ram->setDataInCell(15, 30, AppTypes::DisplayDataModes::BIN);
    // ram->setDataInCell(30, 0xE1, AppTypes::DisplayDataModes::ASM);
    // ram->setDataInCell(4, 0xE2, AppTypes::DisplayDataModes::ASM);

    CPU *cpu{new CPU{&app}};
    cpu->setRamModel(ram);
    // db->loadProgram(1, ram, cpu);



    // GraphModel *graph{new GraphModel(&app)}; // тестовый граф
    // setupTestWires(graph);
    GraphModel *graph1{new GraphModel(&app)}; // граф, для использования в qml
    cpu->setNodeModel(graph1->nodeModel());
    QObject::connect(graph1->nodeModel(), &NodeModel::nodeStatusChanged, cpu, &CPU::onNodeStatusChanged);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.rootContext()->setContextProperty("dataFormatter", dataFormatter);
    // engine.rootContext()->setContextProperty("graphModel", graph);
    engine.rootContext()->setContextProperty("graphModel1", graph1);
    engine.rootContext()->setContextProperty("ramModel", ram);
    engine.rootContext()->setContextProperty("CPU", cpu);
    engine.rootContext()->setContextProperty("programDB", db);
    engine.loadFromModule("EightSigmentDisplay", "Main");


    return app.exec();
}


void setupTestWires(GraphModel *graph){
    graph->addNode(0, {10, 10});
    graph->addNode(11, {60, 10});
    graph->addNode(2, {120, 10});

    graph->addNode(3, {10, 60});
    graph->addNode(4, {10, 120});

    graph->connectNodes(0, 11);
    graph->connectNodes(11, 2);
    graph->connectNodes(0, 3);
    graph->connectNodes(3, 4);

    graph->addNode(5, {10+(60*3),10+(60*3)});
    graph->addNode(6, {60+(60*3),10+(60*3)});
    graph->addNode(7, {120+(60*3),10+(60*3)});
    graph->addNode(8, {10+(60*3),60+(60*3)});
    graph->addNode(9, {10+(60*3),120+(60*3)});


    graph->connectNodes(0, 5);
    graph->connectNodes(11, 6);
    graph->connectNodes(2, 7);

    graph->connectNodes(3, 8);
    graph->connectNodes(4, 9);

}
