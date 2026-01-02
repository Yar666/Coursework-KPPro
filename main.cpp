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
void setupMemory_TestJump(RamModel* ram);
void populateLibrary(ProgramDatabase* db, RamModel* ram);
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

    setupMemory_TestJump(ram);
    db->saveProgram("Jump Test", "Test of JMP, EQ, GT, LT with memory hopping", ram);
    populateLibrary(db, ram);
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
#include "rammodel.h"
#include "programdatabase.h"
#include "AppTypes.h"

// Вспомогательный макрос для краткости
using namespace AppTypes;

void populateLibrary(ProgramDatabase* db, RamModel* ram) {

    // ============================================================
    // 1. ПЕРЕМЕННЫЕ (Variables)
    // a = 20 + 30; b = a + 1;
    // ============================================================
    // Очистка
    ram->clear();

    // Данные (0-15)
    ram->setDataInCell(10, 20, DEC); // Константа 20
    ram->setDataInCell(11, 30, DEC); // Константа 30
    ram->setDataInCell(12, 1,  DEC); // Константа 1
    ram->setDataInCell(13, 0,  DEC); // Переменная A
    ram->setDataInCell(14, 0,  DEC); // Переменная B

    // Код
    // 1. Загружаем 20 в R0
    ram->setDataInCell(0, 0x8A, ASM); // LOAD R0, [10]
    // 2. Загружаем 30 в R1
    ram->setDataInCell(1, 0x9B, ASM); // LOAD R1, [11]
    // 3. R0 = R0 + R1 (20 + 30 = 50)
    ram->setDataInCell(2, 0x01, ASM); // ADD R0, R1
    // 4. Сохраняем R0 в переменную A [13]
    ram->setDataInCell(3, 0x4D, ASM); // STORE R0, [13]

    // 5. Загружаем 1 в R1
    ram->setDataInCell(4, 0x9C, ASM); // LOAD R1, [12]
    // 6. R0 = R0 + R1 (50 + 1 = 51)
    ram->setDataInCell(5, 0x01, ASM); // ADD R0, R1
    // 7. Сохраняем R0 в переменную B [14]
    ram->setDataInCell(6, 0x4E, ASM); // STORE R0, [14]

    ram->setDataInCell(7, 0xF0, ASM); // HALT

    db->saveProgram("1. Variables", "int a = 20+30; int b = a+1;", ram);


    // ============================================================
    // 2. БЕСКОНЕЧНЫЙ ЦИКЛ (Infinite Loop)
    // while(true) { a = a + 1; }
    // ============================================================
    ram->clear();

    ram->setDataInCell(10, 1, DEC); // Константа 1
    ram->setDataInCell(11, 2, DEC); // Адрес начала цикла (строка 2)

    // 0. Инициализация a = 0 (R0)
    ram->setDataInCell(0, 0x8F, ASM); // LOAD R0, [15] (там 0 по умолчанию)
    // 1. Загружаем шаг (1) в R1
    ram->setDataInCell(1, 0x9A, ASM); // LOAD R1, [10]
    // 2. Загружаем адрес прыжка (2) в R2
    ram->setDataInCell(2, 0xAB, ASM); // LOAD R2, [11]

    // --- ЦИКЛ ---
    // 3. a = a + 1
    ram->setDataInCell(3, 0x01, ASM); // ADD R0, R1
    // 4. Прыжок на начало (R2)
    ram->setDataInCell(4, 0x22, ASM); // JMP R2

    db->saveProgram("2. Infinite Loop", "while(true) { a++ }", ram);


    // ============================================================
    // 3. ПЕРЕПОЛНЕНИЕ (Overflow)
    // int a = 127 + 5; (Signed Overflow)
    // ============================================================
    ram->clear();

    ram->setDataInCell(10, 127, DEC);
    ram->setDataInCell(11, 5,   DEC);

    ram->setDataInCell(0, 0x8A, ASM); // LOAD R0, [10] -> 127
    ram->setDataInCell(1, 0x9B, ASM); // LOAD R1, [11] -> 5
    ram->setDataInCell(2, 0x01, ASM); // ADD R0, R1 -> -124 (Overflow flag!)
    ram->setDataInCell(3, 0xF0, ASM); // HALT

    db->saveProgram("3. Arithmetic Overflow", "127 + 5 = -124 (Overflow)", ram);


    // ============================================================
    // 4. НУЛЕВОЙ РЕЗУЛЬТАТ (Zero Flag)
    // 12 - 12 = 0
    // ============================================================
    ram->clear();

    ram->setDataInCell(10, 12, DEC);

    ram->setDataInCell(0, 0x8A, ASM); // LOAD R0, [10]
    ram->setDataInCell(1, 0x9A, ASM); // LOAD R1, [10]
    ram->setDataInCell(2, 0x11, ASM); // SUB R0, R1 -> 0 (Zero flag!)
    ram->setDataInCell(3, 0xF0, ASM); // HALT

    db->saveProgram("4. Zero Result", "12 - 12 = 0 (Sets Z Flag)", ram);


    // ============================================================
    // 5. ОТРИЦАТЕЛЬНОЕ ЧИСЛО (Negative Result)
    // 5 - 110 = -105
    // ============================================================
    ram->clear();

    ram->setDataInCell(10, 5,   DEC);
    ram->setDataInCell(11, 110, DEC);

    ram->setDataInCell(0, 0x8A, ASM); // LOAD R0, [10]
    ram->setDataInCell(1, 0x9B, ASM); // LOAD R1, [11]
    ram->setDataInCell(2, 0x11, ASM); // SUB R0, R1 -> -105 (Negative flag!)
    ram->setDataInCell(3, 0xF0, ASM); // HALT

    db->saveProgram("5. Negative Result", "5 - 110 = -105 (Sets N Flag)", ram);


    // ============================================================
    // 6. ЦИКЛ WHILE (Loop)
    // a = 0; while(a < 5) { a++; }
    // ============================================================
    ram->clear();

    // Данные
    ram->setDataInCell(10, 5, DEC);  // Лимит
    ram->setDataInCell(11, 1, DEC);  // Шаг
    ram->setDataInCell(12, 4, DEC);  // Адрес тела цикла (строка 4)
    ram->setDataInCell(13, 9, DEC);  // Адрес выхода (строка 9)

    // Код
    // 0. a = 0 (R0)
    ram->setDataInCell(0, 0x8F, ASM); // LOAD R0, [15] (0)

    // 1. Лимит в R1
    ram->setDataInCell(1, 0x9A, ASM); // LOAD R1, [10]

    // 2. Адрес тела в R2
    ram->setDataInCell(2, 0xAC, ASM); // LOAD R2, [12]

    // 3. Адрес выхода в R3
    ram->setDataInCell(3, 0xBD, ASM); // LOAD R3, [13]

    // --- ПРОВЕРКА УСЛОВИЯ (Строка 4) ---
    // 4. Сравниваем a (R0) и 5 (R1)
    ram->setDataInCell(4, 0xE1, ASM); // CMP R0, R1

    // 5. Если a < 5 (JMP_LT), прыгаем в ТЕЛО (на адрес 7)
    // Но у нас нет JMP_LT [Address], есть JMP_LT Rx.
    // Нам нужен регистр с адресом тела.
    // Загрузим адрес тела (7) в R2.
    ram->setDataInCell(14, 7, DEC); // Адрес тела
    ram->setDataInCell(5, 0xAE, ASM); // LOAD R2, [14] (в R2 теперь 7)

    ram->setDataInCell(6, 0xC2, ASM); // JMP_LT R2 (Если <, идем на 7)

    // 7. Иначе выход (прыгаем на 12)
    ram->setDataInCell(15, 12, DEC); // Адрес конца
    ram->setDataInCell(7, 0xBF, ASM); // LOAD R3, [15]
    ram->setDataInCell(8, 0x23, ASM); // JMP R3 (Безусловный на выход)

    // --- ТЕЛО ЦИКЛА (Строка 9, перенесено на 7 из-за нумерации) ---
    // Давайте упростим адресацию для наглядности
    // Перепишем чисто:

    // R0 = a (Counter)
    // R1 = 5 (Limit)
    // R2 = 1 (Step)
    // R3 = Jump Target

    // [10]=5, [11]=1, [12]=АдресНачала(3), [13]=АдресКонца(8)
    ram->setDataInCell(10, 5, DEC);
    ram->setDataInCell(11, 1, DEC);
    ram->setDataInCell(12, 3, DEC);
    ram->setDataInCell(13, 8, DEC);

    // 0. Init
    ram->setDataInCell(0, 0x8F, ASM); // R0 = 0
    ram->setDataInCell(1, 0x9A, ASM); // R1 = 5
    ram->setDataInCell(2, 0xAB, ASM); // R2 = 1

    // 3. Loop Check (Label START)
    ram->setDataInCell(3, 0xE1, ASM); // CMP R0, R1 (a - 5)

    // 4. Если a >= 5 (НЕ LT), то выход.
    // У нас нет JMP_GE. Сделаем инверсию:
    // Если a < 5, прыгаем в BODY. Иначе проваливаемся в выход.
    // Загружаем адрес BODY (6) в R3
    ram->setDataInCell(14, 6, DEC);
    ram->setDataInCell(4, 0xBE, ASM); // LOAD R3, [14]
    ram->setDataInCell(5, 0xC3, ASM); // JMP_LT R3 -> GOTO BODY

    // Выход (если условие ложно)
    ram->setDataInCell(8, 0xF0, ASM); // HALT (Конец)

    // 6. BODY
    ram->setDataInCell(6, 0x02, ASM); // ADD R0, R2 (a++)

    // 7. Возврат в начало
    ram->setDataInCell(15, 3, DEC); // Адрес начала
    ram->setDataInCell(7, 0xBF, ASM); // LOAD R3, [15]
    // Прыжок требует еще одной инструкции JMP R3, не влезаем в поток...
    // JMP R3
    ram->setDataInCell(8, 0x23, ASM);
    // HALT сдвигаем на 9
    ram->setDataInCell(9, 0xF0, ASM);

    db->saveProgram("6. While Loop", "Counter from 0 to 5", ram);


    // ============================================================
    // 7. СОРТИРОВКА ПУЗЫРЬКОМ (3 элемента)
    // Array: [20]=50, [21]=10, [22]=30 -> [10, 30, 50]
    // ============================================================
    ram->clear();

    // Массив
    ram->setDataInCell(20, 50, DEC);
    ram->setDataInCell(21, 10, DEC);
    ram->setDataInCell(22, 30, DEC);

    // Указатели
    ram->setDataInCell(10, 20, DEC); // Ptr 0
    ram->setDataInCell(11, 21, DEC); // Ptr 1
    ram->setDataInCell(12, 22, DEC); // Ptr 2
    ram->setDataInCell(13, 10, DEC); // Jump address (SKIP SWAP)

    // --- Шаг 1: Сравнить [20] и [21] ---
    // Загружаем указатели
    ram->setDataInCell(0, 0x9A, ASM); // LOAD R1, [10] -> 20
    ram->setDataInCell(1, 0xAB, ASM); // LOAD R2, [11] -> 21

    // Читаем значения
    ram->setDataInCell(2, 0xE9, ASM); // LOAD_PTR [R1] -> R0 = 50
    // Перекладываем R0 в R3 (R0 нам нужен для второго числа)
    // У нас нет MOV. Используем память как буфер? Или сразу сравним.
    // Нам надо сравнить RAM[R1] и RAM[R2].
    // LOAD_PTR грузит всегда в R0.
    // Придется: Load [R1] -> Store [Temp] -> Load [R2] -> CMP.

    // УПРОЩЕНИЕ: Линейная сортировка без цикла (Swap if needed)
    // Из-за отсутствия MOV сложно сохранить значение.
    // Реализуем "Обмен если R0 > RAM[R2]"

    // ... Этот код займет более 16 ячеек, но у нас 256.
    // Давайте реализуем простой SWAP 20 и 21 безусловно, для примера работы с памятью.

    // 1. R1 = 20, R2 = 21
    ram->setDataInCell(0, 0x9A, ASM);
    ram->setDataInCell(1, 0xAB, ASM);

    // 2. Читаем A (20) в R0
    ram->setDataInCell(2, 0xE9, ASM); // LOAD_PTR [R1] -> 50

    // 3. Сохраняем A в TEMP [255]
    ram->setDataInCell(15, 255, DEC);
    ram->setDataInCell(3, 0xBF, ASM); // LOAD R3, [15] -> 255
    ram->setDataInCell(4, 0xEF, ASM); // STORE_PTR [R3] -> RAM[255] = 50

    // 4. Читаем B (21) в R0
    ram->setDataInCell(5, 0xEA, ASM); // LOAD_PTR [R2] -> 10

    // 5. Пишем B в адрес A (20)
    ram->setDataInCell(6, 0xED, ASM); // STORE_PTR [R1] -> RAM[20] = 10

    // 6. Читаем TEMP (50) в R0
    ram->setDataInCell(7, 0xEB, ASM); // LOAD_PTR [R3] -> 50

    // 7. Пишем TEMP в адрес B (21)
    ram->setDataInCell(8, 0xEE, ASM); // STORE_PTR [R2] -> RAM[21] = 50

    ram->setDataInCell(9, 0xF0, ASM);

    db->saveProgram("7. Swap (Manual Sort)", "Swaps memory [20] and [21]", ram);
}
void setupMemory_TestJump(RamModel* ram) {
    // ==========================================
    // ЗОНА 1: ДАННЫЕ (0x07 - 0x0D)
    // ==========================================
    // Чтобы LOAD (0-15) мог до них дотянуться

    // [7] = 3: Адрес "трамплина" в загрузчике
    ram->setDataInCell(7, 0x03, AppTypes::DisplayDataModes::DEC);

    // [8] = 32 (0x20): Адрес начала основной программы
    ram->setDataInCell(8, 0x20, AppTypes::DisplayDataModes::DEC);

    // [9] = 5: Константа
    ram->setDataInCell(9, 0x05, AppTypes::DisplayDataModes::DEC);

    // [10] = 2: Константа
    ram->setDataInCell(10, 0x02, AppTypes::DisplayDataModes::DEC);

    // [11] = 37 (0x25): Адрес успеха EQ
    ram->setDataInCell(11, 0x25, AppTypes::DisplayDataModes::DEC);

    // [12] = 42 (0x2A): Адрес успеха GT
    ram->setDataInCell(12, 0x2A, AppTypes::DisplayDataModes::DEC);

    // [13] = 32 (0x20): Адрес для цикла (LT -> Начало)
    ram->setDataInCell(13, 0x20, AppTypes::DisplayDataModes::DEC);


    // ==========================================
    // ЗОНА 2: BOOTLOADER (0x00 - 0x06)
    // ==========================================

    // 1. Тест JMP (безусловный).
    // Нам нужно прыгнуть на адрес 3 (минуя яму 2).
    // LOAD R0, [7] -> R0 = 3
    ram->setDataInCell(0, 0x87, AppTypes::DisplayDataModes::ASM);
    // JMP R0 (Opcode 0x2 + Reg 0 = 0x20)
    ram->setDataInCell(1, 0x20, AppTypes::DisplayDataModes::ASM);

    // [ЯМА 1] (Адрес 2)
    ram->setDataInCell(2, 0xFF, AppTypes::DisplayDataModes::ASM);

    // 2. Прыжок в "далекую" память (на 32)
    // Сюда мы попадем после JMP R0.
    // LOAD R3, [8] -> R3 = 32
    ram->setDataInCell(3, 0xB8, AppTypes::DisplayDataModes::ASM); // B = Load R3
    // JMP R3 (Opcode 0x2 + Reg 3 = 0x23)
    ram->setDataInCell(4, 0x23, AppTypes::DisplayDataModes::ASM);

    // [ЯМА 2] (Защита, если не улетим)
    ram->setDataInCell(5, 0xFF, AppTypes::DisplayDataModes::ASM);
    ram->setDataInCell(6, 0xFF, AppTypes::DisplayDataModes::ASM);


    // ==========================================
    // ЗОНА 3: ОСНОВНАЯ ПРОГРАММА (0x20 = 32)
    // ==========================================

    // --- ТЕСТ JMP_EQ ---
    // 32. Инициализация: R0 = 5
    // LOAD R0, [9]
    ram->setDataInCell(32, 0x89, AppTypes::DisplayDataModes::ASM);

    // 33. Загружаем адрес успеха (37) в R2
    // LOAD R2, [11]
    ram->setDataInCell(33, 0xAB, AppTypes::DisplayDataModes::ASM); // A=Load R2, B=addr 11

    // 34. Сравниваем R0(5) и R0(5). Флаг Z=1.
    // CMP R0, R0
    ram->setDataInCell(34, 0xE0, AppTypes::DisplayDataModes::ASM);

    // 35. Прыгаем, если равно.
    // JMP_EQ R2 (Opcode 0x3 + Reg 2 = 0x32)
    ram->setDataInCell(35, 0x32, AppTypes::DisplayDataModes::ASM);

    // [ЯМА 3] (36)
    ram->setDataInCell(36, 0xFF, AppTypes::DisplayDataModes::ASM);


    // --- ТЕСТ JMP_GT ---
    // 37. Сюда прилетели. Грузим 2 в R1.
    // LOAD R1, [10]
    ram->setDataInCell(37, 0x9A, AppTypes::DisplayDataModes::ASM);

    // 38. Загружаем адрес успеха (42) в R3
    // LOAD R3, [12]
    ram->setDataInCell(38, 0xBC, AppTypes::DisplayDataModes::ASM);

    // 39. Сравниваем R0(5) и R1(2). (GT)
    // CMP R0, R1
    ram->setDataInCell(39, 0xE1, AppTypes::DisplayDataModes::ASM);

    // 40. Прыгаем, если больше.
    // JMP_GT R3 (Opcode 0xD + Reg 3 = 0xD3)
    ram->setDataInCell(40, 0xD3, AppTypes::DisplayDataModes::ASM);

    // [ЯМА 4] (41)
    ram->setDataInCell(41, 0xFF, AppTypes::DisplayDataModes::ASM);


    // --- ТЕСТ JMP_LT (Зацикливание) ---
    // 42. R0 = 2
    // LOAD R0, [10]
    ram->setDataInCell(42, 0x8A, AppTypes::DisplayDataModes::ASM);

    // 43. R1 = 5
    // LOAD R1, [9]
    ram->setDataInCell(43, 0x99, AppTypes::DisplayDataModes::ASM);

    // 44. Адрес начала (32) в R2
    // LOAD R2, [13]
    ram->setDataInCell(44, 0xAD, AppTypes::DisplayDataModes::ASM);

    // 45. Сравниваем 2 и 5. (LT)
    // CMP R0, R1
    ram->setDataInCell(45, 0xE1, AppTypes::DisplayDataModes::ASM);

    // 46. Прыгаем в начало.
    // JMP_LT R2 (Opcode 0xC + Reg 2 = 0xC2)
    ram->setDataInCell(46, 0xC2, AppTypes::DisplayDataModes::ASM);

    // [ЯМА 5] (47)
    ram->setDataInCell(47, 0xFF, AppTypes::DisplayDataModes::ASM);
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
