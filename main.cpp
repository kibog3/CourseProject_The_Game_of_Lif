
//Курсовой проект «Игра "Жизнь"»


/*
Содержание
1. Правила игры

Место действия игры — Вселенная. Это размеченная на клетки ограниченная плоскость.

Каждая клетка на этой плоскости может находиться в двух состояниях: быть «живой», то есть заполненной, или быть «мёртвой», то есть пустой. Клетка имеет восемь соседей, окружающих её.

Распределение живых клеток в начале игры называется первым поколением. Каждое следующее поколение рассчитывается на основе предыдущего по правилам:

    В пустой (мёртвой) клетке, рядом с которой ровно три живых клетки, зарождается жизнь.
    Если у живой клетки есть две или три живых соседки, то эта клетка продолжает жить. В противном случае, если соседей меньше двух или больше трёх, клетка умирает «от одиночества» или «от перенаселённости».

Игра прекращается, если:

    на поле не останется ни одной «живой» клетки;
    при очередном шаге ни одна из клеток не меняет своего состояния, то есть складывается стабильная конфигурация.

Игрок не принимает прямого участия в игре, а только расставляет начальную конфигурацию «живых» клеток, которые затем взаимодействуют согласно правилам уже без его участия. Он является наблюдателем.
2. Требования к решению

Реализация должна удовлетворять требованиям и ограничениям:

    Текущее состояние Вселенной выводится на консоль в виде таблицы из символов, разделённых пробелом. Мёртвая клетка помечается символом -, живая клетка помечается символом *. Ниже приведены примеры.
    На каждом шаге на консоль должно выводиться текущее состояние Вселенной, а также информация о номере поколения и количестве живых клеток на текущий момент.
    При завершении игры на консоли должно присутствовать состояние Вселенной на момент окончания игры, номер поколения, количество живых клеток и причина завершения игры.
    При расчёте состояния клеток на границах игрового поля учитываются только соседние клетки. У клеток на границе игрового поля соседних клеток будет меньше 8.
    Для инициализации Вселенной использовать текстовый файл. Файл имеет структуру: первые два числа — это количество строк и количество столбцов в сетке Вселенной. Затем идёт информация о распределении живых клеток. Распределение состоит из неопределённого количества пар чисел, где каждая пара состоит из номера строки и номера столбца живой клетки.

Примеры входного файла, соответствующее ему начальное состояние Вселенной и конечное состояние:

*/




#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>

#define INPUT_FILE "input.txt" // входной файл с начальными значениями Вселенной

class Space {

    int height{ 0 }; // высота Вселенной (количество строк), берется из файла INPUT_FILE
    int width{ 0 }; // ширина Вселенной (количество столбцов), берется из файла INPUT_FILE

    // сразу инициализируем, потому что в деструкторе вызывается delete. в программе память может быть не выделена
    // при определенных условиях (в конструкторе)
    bool** matrix_now{ nullptr }; // текущее состояния Вселенной. true - клетка жива, false - не жива
    bool** matrix_old{ nullptr }; // прошлое состояние Вселенной


public:

    bool live{ false }; // конец игры. false - да, конец

    int population{ 1 }; // номер поколения

    int active{ 0 }; // количество живых (активных) клеток

    int mistake{ 0 }; // сюда записывается номер ошибки, если возникнет при создании Вселенной
    
    Space(const std::string& nameInputFile = INPUT_FILE); // конструктор, считывает файл и создает Вселенную

    ~Space(); // деструктор. очистка выделенной динамичесой памяти

    void print(const std::string& text = ""); // выводит на консоль массив + номер поколения + количество живых клеток
    // + текст (например, если игра завершилась)

    void logic(); // основная логика подсчета и проверок на выполнение условий
};



int main() {

    Space space(INPUT_FILE);

    while (space.live) {

        space.print();
        Sleep(1000);
        space.logic();

    }


    if (space.active == 0)  space.print(" All cells are dead. Game over!");
    else space.print(" The word has stagnated. Game over!");

    system("pause");

    return 0;
}




Space::Space(const std::string& nameInputFile) {

    std::ifstream fin(nameInputFile.c_str());
    if (fin.is_open()) {

        // если не получилось считать из файла или значения не положительные
        // + защита от очень больших чисел, которые создадут большой массив
        if (!(fin >> height) || !(fin >> width) || height <= 0 || width <= 0 || height > 100 || width > 100) {
            fin.close();
            width = 0;
            height = 0; // обнуляю, потому что в деструкторе циклом чистится память, которая не выделена.
            mistake = 2;
            return;
        }


        // создаем массив (выделяем память)
        matrix_now = new bool* [height];
        matrix_old = new bool* [height];

        for (int i = 0; i < height; ++i) {
            matrix_now[i] = new bool[width] {};
            matrix_old[i] = new bool[width] {};
        }


        int y{ 0 }, x{ 0 }; // сюда считываем координаты из файла, пока считываются
        while ((fin >> y) && (fin >> x)) {
            if (y < 0 || x < 0 || y >= height || x >= width) {
                fin.close();
                mistake = 3;
                // память выделена, однако удаляться будет в дeструкторе
                return;
            }
            matrix_now[y][x] = true;
            active++;
        }
        fin.close();

        live = true; // если все успешно, то Вселенная создана
    }
    else {
        mistake = 1;
    }

}

Space::~Space() {

    for (int i = 0; i < height; i++) {
        delete[] matrix_now[i];
        delete[] matrix_old[i];
    }

    delete[] matrix_now;
    delete[] matrix_old;

}

void Space::print(const std::string& text) {

    //if (live == false && text != "") return;

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, 0 }); // перемещаем курсор в начало

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            if (matrix_now[i][j] == true) std::cout << " *";
            else std::cout << " -";
        }
        std::cout << "    " << std::endl;
    }
    std::cout << " Generation: " << population << ". Alive cells: " << active << "                  " << std::endl;
    std::cout << text.c_str() << std::endl;

}

void Space::logic() {
    if (live == false) return;

    population++;

    for (int i = 0; i < height; ++i)
        for (int j = 0; j < width; ++j)
            matrix_old[i][j] = matrix_now[i][j];


    // создаем увеличенный массив, что бы за границу не выйти
    // увеличенные границы в расчет не беруться, тк там false


    int h = height + 2;
    int w = width + 2;


    bool** matrix_temp = new bool* [h];
    for (int i = 0; i < h; ++i)
        matrix_temp[i] = new bool[w] {};


    for (int i = 1; i < h - 1; ++i)
        for (int j = 1; j < w - 1; ++j)
            matrix_temp[i][j] = matrix_now[i - 1][j - 1];



    //////////////////////

    for (int i = 1; i < h - 1; ++i) {
        for (int j = 1; j < w - 1; ++j) {

            int score{ 0 }; // сколько живых клеток во круг текущей клетки

            if (matrix_temp[i - 1][j - 1] == true) score++;
            if (matrix_temp[i - 1][j] == true) score++;
            if (matrix_temp[i - 1][j + 1] == true) score++;

            if (matrix_temp[i][j + 1] == true) score++;

            if (matrix_temp[i + 1][j + 1] == true) score++;
            if (matrix_temp[i + 1][j] == true) score++;
            if (matrix_temp[i + 1][j - 1] == true) score++;

            if (matrix_temp[i][j - 1] == true) score++;



            if (matrix_temp[i][j] == false && score == 3) {
                matrix_now[i - 1][j - 1] = true;
            }
            else if (matrix_temp[i][j] == true && score != 2 && score != 3) {
                matrix_now[i - 1][j - 1] = false;
            }

        }
    }

    for (int i = 0; i < h; ++i)
        delete[] matrix_temp[i];
    delete[] matrix_temp;


    //////////////////////

    bool stability{ true }; // проверяем на усточивое состояние клетки
    active = 0;
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            if (matrix_now[i][j] == true)
                active++; // подсчитываем сколько активных клеток

            if (stability && matrix_old[i][j] != matrix_now[i][j]) { // если хоть одна отличается, то состояние не стабильное
                stability = false;
            }
        }
    }

    if (active == 0 || stability == true)
        live = false;
}