/*==================================================================
 * Назначение: Программа анализа функций Y(x), V(x), графиков,
 *             работы с массивами и файлами (ПЗ 1-3).
 * Автор:      студент гр. бИД-262 Быханов А. А. (Вариант 3)
 *================================================================*/
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>

#define EPSILON 1e-9
#define MAX_SHAGOV 499
#define SHIRINA_GRAFIKA 35
#define VYSOTA_GRAFIKA 20
#define MAX_TOCHEK 1000
#define MAX_VVOD 500
#define KOLVO_DESYAT 10
#define MAX_IMYA 256

#define FUNKCIYA_Y 1
#define FUNKCIYA_V 2

#define OTREZOK 1
#define INTERVAL 2
#define POLUINTERVAL_LEVYJ 3
#define POLUINTERVAL_PRAVYJ 4

// Прототипы пользовательских функций
int proverka_celogo( int kod, int chislo, int min_z, int max_z );
int proverka_odz( double x, int nomer_f );
double raschet_y( double x );
double raschet_v( double x );
// Проверка границ интервала, шага и подсчет числа шагов
int proverka_setki( double x1, double x2, double shag );
int najti_maksimum( double mas[], int razmer );
int find_func( double mas[], int razmer, double y, double toch );
// Вставка средних арифметических (> порога) между соседями
int calc_func( double ishod[], int razmer, double porog,
               double novyj[] );
int chitat_fajl( char imya[], double mas_arg[], int maks );
int pisat_fajl( char imya[], double mas_x[], double mas_y[],
                int razmer, char f_buk );

/*------------------------------------------------------------------
 * Главная функция: пошаговый диалог, ввод и вывод результатов.
 *----------------------------------------------------------------*/
int main()
{
    int razdel = -1, podmenyu = -1, kod = 0, nomer_f = 0;
    int tip_int = 0, shagov = 0, graf_shag = 0, kolvo = 0, i = 0;
    int stroka = 0, stolbec = 0, pechat = 0, est_tochki = 0;
    int razmer_mas = 0, nov_razmer = 0, est_tablica = 0;
    int najden = -1, indeks_max = -1, status_f = 0, istochnik = 0;
    int nuzhn_str = 0, pechat_uzel = 1, est_vvod = 0;
    double x = 0.0, x1 = 0.0, x2 = 0.0, shag = 0.0, tek_x = 0.0;
    double rez = 0.0, min_y = 0.0, max_y = 0.0, shag_y = 0.0;
    double tek_y = 0.0, porog = 0.0, iskomoe = 0.0, toch = 0.0;
    double kon_x = 0.0, dolya = 0.0;
    double vvod_x[MAX_VVOD], mas_x[MAX_TOCHEK];
    double mas_y[MAX_TOCHEK], nov_mas[MAX_TOCHEK];
    char imya_f = 'Y', imya_fajla[MAX_IMYA];

    setlocale( LC_ALL, ".UTF-8" );
    puts( "==========================================================" );
    puts( "  Курсовой проект: \"Разработка программы анализа функций\"" );
    puts( "  Выполнил: студент гр. бИД-262 Быханов А. А. (Вариант 3)" );
    puts( "==========================================================" );
    puts( "Привет! Эта программа помогает вычислять значения функций" );
    puts( "Y(x) и V(x), строить их таблицы и графики, а также" );
    puts( "работать с массивами чисел и текстовыми файлами.\n" );
    puts( "Исследуемые функции:" );
    puts( "  Y(x) = x * ln(x^4) - tg(sqrt(1 + x^2))" );
    puts( "  V(x) = 0.25 * ln(1 + x^(1/5)) + cos^2(phi(x) + 1)" );

    while( razdel != 0 )
    {
        puts( "\n--- ГЛАВНОЕ МЕНЮ ---" );
        puts( "С чем вы хотите поработать?" );
        puts( "  1 - Вычисление значений функций Y(x) и V(x)" );
        puts( "  2 - Построение графика функции Y(x) или V(x)" );
        puts( "  3 - Работа с массивами и текстовыми файлами" );
        puts( "  0 - Выход из программы" );
        printf( "Ваш выбор (0-3): " );
        kod = scanf( "%d", &razdel );
        scanf( "%*[^\n]" );
        getchar();
        if( !proverka_celogo( kod, razdel, 0, 3 ) )
        {
            puts( "Ошибка: введите число от 0 до 3." );
            razdel = -1;
            continue;
        }
        if( razdel == 0 )
            break;

        // Раздел 1: Вычисление значений функций
        if( razdel == 1 )
        {
            podmenyu = -1;
            while( podmenyu != 0 )
            {
                puts( "\n--- ВЫЧИСЛЕНИЕ ФУНКЦИЙ ---" );
                puts( "Выберите способ расчета:" );
                puts( "  1 - Вычислить значение в одной точке x" );
                puts( "  2 - Построить таблицу на промежутке с шагом h" );
                puts( "  3 - Вычислить для нескольких введенных чисел x" );
                puts( "  4 - Вычислить 10 значений от xmin с шагом dx" );
                puts( "  5 - Вычислить для N случайных чисел на интервале" );
                puts( "  0 - Вернуться в главное меню" );
                printf( "Ваш выбор (0-5): " );
                kod = scanf( "%d", &podmenyu );
                scanf( "%*[^\n]" );
                getchar();
                if( !proverka_celogo( kod, podmenyu, 0, 5 ) )
                {
                    puts( "Ошибка: введите число от 0 до 5." );
                    podmenyu = -1;
                    continue;
                }
                if( podmenyu == 0 )
                    break;

                printf( "Для какой функции считать? "
                        "(1 - Y(x), 2 - V(x), 0 - назад): " );
                kod = scanf( "%d", &nomer_f );
                scanf( "%*[^\n]" );
                getchar();
                if( !proverka_celogo( kod, nomer_f, 0, 2 ) ||
                    nomer_f == 0 )
                    continue;
                imya_f = ( nomer_f == FUNKCIYA_Y ) ? 'Y' : 'V';

                if( podmenyu == 1 )
                {
                    printf( "Введите значение аргумента x: " );
                    kod = scanf( "%lf", &x );
                    scanf( "%*[^\n]" );
                    getchar();
                    if( kod != 1 )
                        puts( "Ошибка: введите число." );
                    else if( !proverka_odz( x, nomer_f ) )
                        puts( "Ошибка: x вне ОДЗ или потеря точности." );
                    else
                    {
                        rez = ( nomer_f == FUNKCIYA_Y )
                              ? raschet_y( x ) : raschet_v( x );
                        printf( "%c(%.4lf) = %.6lf\n", imya_f, x, rez );
                    }
                }
                else if( podmenyu == 2 )
                {
                    puts( "Выберите тип границ:" );
                    puts( "  1 - отрезок [x1, x2], 2 - интервал (x1, x2)" );
                    puts( "  3 - [x1, x2),         4 - (x1, x2], 0 - назад" );
                    printf( "Ваш выбор (0-4): " );
                    kod = scanf( "%d", &tip_int );
                    scanf( "%*[^\n]" );
                    getchar();
                    if( !proverka_celogo( kod, tip_int, 0, 4 ) ||
                        tip_int == 0 )
                        continue;
                    printf( "Введите левую границу x1, правую x2 "
                            "и шаг h (> 0): " );
                    kod = scanf( "%lf %lf %lf", &x1, &x2, &shag );
                    scanf( "%*[^\n]" );
                    getchar();
                    shagov = proverka_setki( x1, x2, shag );
                    if( kod != 3 || shagov < 0 )
                    {
                        puts( "Ошибка: неверные границы или шаг." );
                        continue;
                    }
                    pechat = 0;
                    razmer_mas = 0;
                    est_tablica = 1;
                    printf( "\n      x       |      %c(x)\n", imya_f );
                    for( i = 0; i <= shagov; i++ )
                    {
                        tek_x = x1 + i * shag;
                        if( tek_x > x2 )
                            tek_x = x2;
                        pechat_uzel = 1;
                        if( ( tip_int == INTERVAL ||
                              tip_int == POLUINTERVAL_PRAVYJ ) && i == 0 )
                            pechat_uzel = 0;
                        if( ( tip_int == INTERVAL ||
                              tip_int == POLUINTERVAL_LEVYJ ) &&
                            fabs( tek_x - x2 ) <= EPSILON )
                            pechat_uzel = 0;
                        if( !pechat_uzel )
                            continue;
                        pechat++;
                        if( !proverka_odz( tek_x, nomer_f ) )
                            printf( "%13.4lf | не определена\n", tek_x );
                        else
                        {
                            rez = ( nomer_f == FUNKCIYA_Y )
                                  ? raschet_y( tek_x ) : raschet_v( tek_x );
                            printf( "%13.4lf | %12.6lf\n", tek_x, rez );
                            mas_x[razmer_mas] = tek_x;
                            mas_y[razmer_mas++] = rez;
                        }
                    } // for
                    if( pechat == 0 )
                        puts( "В выбранном промежутке нет узлов." );
                    printf( "Сохранено в таблицу: %d знач.\n",
                            razmer_mas );
                }
                else
                {
                    est_vvod = 1;
                    if( podmenyu == 3 || podmenyu == 5 )
                    {
                        printf( "Сколько значений (от 1 до %d)? ",
                                MAX_VVOD );
                        kod = scanf( "%d", &kolvo );
                        scanf( "%*[^\n]" );
                        getchar();
                        if( !proverka_celogo( kod, kolvo, 1, MAX_VVOD ) )
                            continue;
                    }
                    else
                        kolvo = KOLVO_DESYAT;

                    if( podmenyu == 3 )
                    {
                        for( i = 0; i < kolvo; i++ )
                        {
                            printf( "Введите x[%d]: ", i + 1 );
                            kod = scanf( "%lf", &tek_x );
                            scanf( "%*[^\n]" );
                            getchar();
                            if( kod != 1 )
                            {
                                i--;
                                continue;
                            }
                            vvod_x[i] = tek_x;
                        } // for
                    }
                    else if( podmenyu == 4 )
                    {
                        printf( "Введите начальное xmin и шаг dx (> 0): " );
                        kod = scanf( "%lf %lf", &x1, &shag );
                        scanf( "%*[^\n]" );
                        getchar();
                        if( kod != 2 || shag <= 0.0 )
                            est_vvod = 0;
                        for( i = 0; i < kolvo && est_vvod; i++ )
                            vvod_x[i] = x1 + i * shag;
                    }
                    else
                    {
                        printf( "Введите границы xmin и xmax "
                                "(xmin < xmax): " );
                        kod = scanf( "%lf %lf", &x1, &x2 );
                        scanf( "%*[^\n]" );
                        getchar();
                        if( kod != 2 || x1 >= x2 )
                            est_vvod = 0;
                        for( i = 0; i < kolvo && est_vvod; i++ )
                        {
                            dolya = ( (double)rand() + 1.0 ) /
                                    ( (double)RAND_MAX + 2.0 );
                            vvod_x[i] = x1 + dolya * ( x2 - x1 );
                        } // for
                    }
                    if( !est_vvod )
                    {
                        puts( "Ошибка параметров ввода." );
                        continue;
                    }
                    razmer_mas = 0;
                    est_tablica = 1;
                    printf( "\n      x       |      %c(x)\n", imya_f );
                    for( i = 0; i < kolvo; i++ )
                    {
                        tek_x = vvod_x[i];
                        if( !proverka_odz( tek_x, nomer_f ) )
                            printf( "%13.4lf | не определена\n", tek_x );
                        else
                        {
                            rez = ( nomer_f == FUNKCIYA_Y )
                                  ? raschet_y( tek_x ) : raschet_v( tek_x );
                            printf( "%13.4lf | %12.6lf\n", tek_x, rez );
                            mas_x[razmer_mas] = tek_x;
                            mas_y[razmer_mas++] = rez;
                        }
                    } // for
                    printf( "Сохранено в таблицу: %d знач.\n",
                            razmer_mas );
                }
            } // while
        }
        // Раздел 2: Построение графика
        else if( razdel == 2 )
        {
            podmenyu = -1;
            while( podmenyu != 0 )
            {
                puts( "\n--- ПОСТРОЕНИЕ ГРАФИКА ---" );
                puts( "Для какой функции построить график в консоли?" );
                puts( "  1 - Y(x) = x * ln(x^4) - tg(sqrt(1 + x^2))" );
                puts( "  2 - V(x) = 0.25 * ln(1 + x^(1/5)) + cos^2(phi+1)" );
                puts( "  0 - Вернуться в главное меню" );
                printf( "Ваш выбор (0-2): " );
                kod = scanf( "%d", &podmenyu );
                scanf( "%*[^\n]" );
                getchar();
                if( !proverka_celogo( kod, podmenyu, 0, 2 ) )
                {
                    podmenyu = -1;
                    continue;
                }
                if( podmenyu == 0 )
                    break;
                nomer_f = podmenyu;
                imya_f = ( nomer_f == FUNKCIYA_Y ) ? 'Y' : 'V';

                printf( "Введите начало x1, конец x2 и шаг h (> 0): " );
                kod = scanf( "%lf %lf %lf", &x1, &x2, &shag );
                scanf( "%*[^\n]" );
                getchar();
                shagov = proverka_setki( x1, x2, shag );
                if( kod != 3 || shagov < 0 )
                {
                    puts( "Ошибка: неверные границы или шаг." );
                    continue;
                }
                graf_shag = ( shagov + 1 > SHIRINA_GRAFIKA )
                            ? SHIRINA_GRAFIKA : ( shagov + 1 );
                est_tochki = 0;
                for( stolbec = 0; stolbec < graf_shag; stolbec++ )
                {
                    tek_x = x1 + stolbec * shag;
                    if( tek_x > x2 )
                        tek_x = x2;
                    if( proverka_odz( tek_x, nomer_f ) )
                    {
                        rez = ( nomer_f == FUNKCIYA_Y )
                              ? raschet_y( tek_x ) : raschet_v( tek_x );
                        if( !est_tochki || rez < min_y )
                            min_y = rez;
                        if( !est_tochki || rez > max_y )
                            max_y = rez;
                        est_tochki = 1;
                    }
                } // for
                if( !est_tochki )
                {
                    puts( "Функция не определена на участке." );
                    continue;
                }
                if( fabs( max_y - min_y ) < EPSILON )
                    max_y = min_y + 1.0;

                shag_y = ( max_y - min_y ) / ( VYSOTA_GRAFIKA - 1 );
                tek_y = max_y;
                kon_x = x1 + ( graf_shag - 1 ) * shag;
                if( kon_x > x2 )
                    kon_x = x2;

                printf( "\nГрафик %c(x) на [%.3lf; %.3lf]:\n",
                        imya_f, x1, kon_x );
                for( stroka = 0; stroka < VYSOTA_GRAFIKA; stroka++ )
                {
                    printf( "%9.3lf |", tek_y );
                    for( stolbec = 0; stolbec < graf_shag; stolbec++ )
                    {
                        tek_x = x1 + stolbec * shag;
                        if( tek_x > x2 )
                            tek_x = x2;
                        if( proverka_odz( tek_x, nomer_f ) )
                        {
                            rez = ( nomer_f == FUNKCIYA_Y )
                                  ? raschet_y( tek_x ) : raschet_v( tek_x );
                            nuzhn_str = (int)( ( max_y - rez ) /
                                               shag_y + 0.5 );
                            printf( ( nuzhn_str == stroka ) ? " *" : "  " );
                        }
                        else
                            printf( "  " );
                    } // for
                    printf( "\n" );
                    tek_y -= shag_y;
                } // for
                printf( "          +" );
                for( stolbec = 0; stolbec < graf_shag; stolbec++ )
                    printf( ( stolbec == 0 || stolbec == graf_shag - 1 ||
                              stolbec == graf_shag / 2 ) ? "-|" : "--" );
                printf( "-> x\n           %-7.2lf", x1 );
                for( stolbec = 3; stolbec < graf_shag - 1; stolbec++ )
                    printf( "  " );
                printf( "%.2lf\n", kon_x );
            } // while
        }
        // Раздел 3: Массивы и файлы
        else if( razdel == 3 )
        {
            podmenyu = -1;
            while( podmenyu != 0 )
            {
                puts( "\n--- МАССИВЫ И ФАЙЛЫ ---" );
                puts( "Выберите действие (используется текущая таблица):" );
                puts( "  1 - Прочитать аргументы x из файла и вычислить" );
                puts( "  2 - Сохранить текущую таблицу в текстовый файл" );
                puts( "  3 - Найти наибольшее значение среди результатов" );
                puts( "  4 - Найти аргумент x по значению функции" );
                puts( "  5 - Вставить среднее между соседями (> порога)" );
                puts( "  0 - Вернуться в главное меню" );
                printf( "Ваш выбор (0-5): " );
                kod = scanf( "%d", &podmenyu );
                scanf( "%*[^\n]" );
                getchar();
                if( !proverka_celogo( kod, podmenyu, 0, 5 ) )
                {
                    podmenyu = -1;
                    continue;
                }
                if( podmenyu == 0 )
                    break;

                if( podmenyu == 1 )
                {
                    printf( "Имя файла для чтения (напр. input.txt): " );
                    scanf( "%255s", imya_fajla );
                    scanf( "%*[^\n]" );
                    getchar();
                    printf( "Для какой функции считать? "
                            "(1 - Y(x), 2 - V(x), 0 - назад): " );
                    kod = scanf( "%d", &nomer_f );
                    scanf( "%*[^\n]" );
                    getchar();
                    if( !proverka_celogo( kod, nomer_f, 0, 2 ) ||
                        nomer_f == 0 )
                        continue;
                    imya_f = ( nomer_f == FUNKCIYA_Y ) ? 'Y' : 'V';
                    status_f = chitat_fajl( imya_fajla, vvod_x, MAX_VVOD );
                    if( status_f < 0 )
                    {
                        puts( "Ошибка чтения файла." );
                        continue;
                    }
                    kolvo = status_f;
                    razmer_mas = 0;
                    est_tablica = 1;
                    printf( "\n      x       |      %c(x)\n", imya_f );
                    for( i = 0; i < kolvo; i++ )
                    {
                        tek_x = vvod_x[i];
                        if( !proverka_odz( tek_x, nomer_f ) )
                            printf( "%13.4lf | не определена\n", tek_x );
                        else
                        {
                            rez = ( nomer_f == FUNKCIYA_Y )
                                  ? raschet_y( tek_x ) : raschet_v( tek_x );
                            printf( "%13.4lf | %12.6lf\n", tek_x, rez );
                            mas_x[razmer_mas] = tek_x;
                            mas_y[razmer_mas++] = rez;
                        }
                    } // for
                    printf( "Сохранено: %d из %d.\n", razmer_mas, kolvo );
                }
                else if( podmenyu == 2 )
                {
                    if( razmer_mas <= 0 || !est_tablica )
                    {
                        puts( "Таблица пуста!" );
                        continue;
                    }
                    printf( "Имя файла для сохранения (напр. out.txt): " );
                    scanf( "%255s", imya_fajla );
                    scanf( "%*[^\n]" );
                    getchar();
                    status_f = pisat_fajl( imya_fajla, mas_x, mas_y,
                                           razmer_mas, imya_f );
                    puts( ( status_f == 1 ) ? "Таблица сохранена."
                                            : "Ошибка записи." );
                }
                else if( podmenyu == 3 )
                {
                    if( razmer_mas <= 0 )
                        puts( "Массив пуст." );
                    else
                    {
                        indeks_max = najti_maksimum( mas_y, razmer_mas );
                        printf( "Наибольшее значение: %.6lf (индекс %d)\n",
                                mas_y[indeks_max], indeks_max );
                    }
                }
                else if( podmenyu == 4 )
                {
                    if( razmer_mas <= 0 || !est_tablica )
                    {
                        puts( "Таблица пуста!" );
                        continue;
                    }
                    printf( "Искомое значение функции и точность: " );
                    kod = scanf( "%lf %lf", &iskomoe, &toch );
                    scanf( "%*[^\n]" );
                    getchar();
                    if( kod != 2 || toch < 0.0 )
                        continue;
                    najden = find_func( mas_y, razmer_mas, iskomoe, toch );
                    if( najden >= 0 )
                        printf( "Найдено: x = %.4lf, %c(x) = %.6lf\n",
                                mas_x[najden], imya_f, mas_y[najden] );
                    else
                        puts( "Не найдено (код -1)." );
                }
                else if( podmenyu == 5 )
                {
                    istochnik = 2;
                    if( razmer_mas > 0 && razmer_mas <= MAX_VVOD )
                    {
                        printf( "Использовать массив из памяти (%d эл.)? "
                                "(1 - да, 2 - ввести новый): ",
                                razmer_mas );
                        kod = scanf( "%d", &istochnik );
                        scanf( "%*[^\n]" );
                        getchar();
                        if( !proverka_celogo( kod, istochnik, 1, 2 ) )
                            continue;
                    }
                    if( istochnik == 2 )
                    {
                        printf( "Количество N (1-%d): ", MAX_VVOD );
                        kod = scanf( "%d", &kolvo );
                        scanf( "%*[^\n]" );
                        getchar();
                        if( !proverka_celogo( kod, kolvo, 1, MAX_VVOD ) )
                            continue;
                        for( i = 0; i < kolvo; i++ )
                        {
                            printf( "A[%d]: ", i );
                            kod = scanf( "%lf", &tek_x );
                            scanf( "%*[^\n]" );
                            getchar();
                            if( kod != 1 )
                            {
                                i--;
                                continue;
                            }
                            mas_y[i] = tek_x;
                        } // for
                        razmer_mas = kolvo;
                    }
                    printf( "Введите пороговое значение: " );
                    kod = scanf( "%lf", &porog );
                    scanf( "%*[^\n]" );
                    getchar();
                    if( kod != 1 )
                        continue;
                    nov_razmer = calc_func( mas_y, razmer_mas, porog,
                                            nov_mas );
                    printf( "Итог (%d эл.): [ ", nov_razmer );
                    for( i = 0; i < nov_razmer; i++ )
                    {
                        mas_y[i] = nov_mas[i];
                        printf( "%.4lf ", mas_y[i] );
                    } // for
                    puts( "]" );
                    razmer_mas = nov_razmer;
                    est_tablica = 0;
                }
            } // while
        }
    } // while
    return 0;
}

/*------------------------------------------------------------------
 * Единая проверка целого числа в диапазоне [min_z, max_z].
 *----------------------------------------------------------------*/
int proverka_celogo( int kod, int chislo, int min_z, int max_z )
{
    if( kod != 1 || chislo < min_z || chislo > max_z )
        return 0;
    return 1;
}

/*------------------------------------------------------------------
 * Проверяет ОДЗ и ограничения точности для функции (1 или 2).
 *----------------------------------------------------------------*/
int proverka_odz( double x, int nomer_f )
{
    double koren = 0.0, koren_5 = 0.0;

    if( nomer_f == FUNKCIYA_Y )
    {
        if( fabs( x ) < EPSILON )
            return 0;
        koren = sqrt( 1.0 + pow( x, 2.0 ) );
        if( fabs( cos( koren ) ) < EPSILON )
            return 0;
        return 1;
    }
    if( x <= -1.0 )
        return 0;
    koren_5 = ( x < 0.0 ) ? -pow( -x, 0.2 ) : pow( x, 0.2 );
    if( 1.0 + koren_5 <= EPSILON )
        return 0;
    return 1;
}

/*------------------------------------------------------------------
 * Вычисляет значение Y(x) = x * ln(x^4) - tg(sqrt(1 + x^2)).
 *----------------------------------------------------------------*/
double raschet_y( double x )
{
    return x * log( pow( x, 4.0 ) ) -
           tan( sqrt( 1.0 + pow( x, 2.0 ) ) );
}

/*------------------------------------------------------------------
 * Вычисляет значение V(x) = 0.25*ln(1+x^(1/5)) + cos^2(phi(x)+1).
 *----------------------------------------------------------------*/
double raschet_v( double x )
{
    double koren_5 = 0.0, phi = 0.0;

    koren_5 = ( x < 0.0 ) ? -pow( -x, 0.2 ) : pow( x, 0.2 );
    phi = ( x < 1.0 ) ? pow( x, 2.0 ) : ( x + 1.0 );
    return 0.25 * log( 1.0 + koren_5 ) + pow( cos( phi + 1.0 ), 2.0 );
}

/*------------------------------------------------------------------
 * Проверяет границы интервала, шаг и вычисляет число шагов.
 *----------------------------------------------------------------*/
int proverka_setki( double x1, double x2, double shag )
{
    double chislo_shagov = 0.0;

    if( shag <= 0.0 || x1 > x2 )
        return -1;
    chislo_shagov = floor( ( x2 - x1 ) / shag + EPSILON );
    if( chislo_shagov > MAX_SHAGOV )
        return -1;
    return (int)chislo_shagov;
}

/*------------------------------------------------------------------
 * Находит индекс максимального значения в массиве.
 *----------------------------------------------------------------*/
int najti_maksimum( double mas[], int razmer )
{
    int i = 0, ind_max = 0;

    if( razmer <= 0 )
        return -1;
    for( i = 1; i < razmer; i++ )
        if( mas[i] > mas[ind_max] )
            ind_max = i;
    return ind_max;
}

/*------------------------------------------------------------------
 * Линейный поиск значения y в массиве с точностью toch.
 *----------------------------------------------------------------*/
int find_func( double mas[], int razmer, double y, double toch )
{
    int i = 0;

    if( razmer <= 0 || toch < 0.0 )
        return -1;
    for( i = 0; i < razmer; i++ )
        if( fabs( mas[i] - y ) <= toch )
            return i;
    return -1;
}

/*------------------------------------------------------------------
 * Вставляет между соседними элементами их среднее (> порога).
 *----------------------------------------------------------------*/
int calc_func( double ishod[], int razmer, double porog,
               double novyj[] )
{
    int i = 0, nov_ind = 0;
    double srednee = 0.0;

    if( razmer <= 0 || razmer > MAX_VVOD )
        return 0;
    for( i = 0; i < razmer; i++ )
    {
        novyj[nov_ind] = ishod[i];
        nov_ind++;
        if( i < razmer - 1 )
        {
            srednee = ( ishod[i] + ishod[i + 1] ) / 2.0;
            if( srednee > porog )
            {
                novyj[nov_ind] = srednee;
                nov_ind++;
            }
        }
    } // for
    return nov_ind;
}

/*------------------------------------------------------------------
 * Считывает вещественные аргументы из файла в массив.
 *----------------------------------------------------------------*/
int chitat_fajl( char imya[], double mas_arg[], int maks )
{
    FILE *fajl = NULL;
    int schet = 0, scan_res = 0;
    double tek = 0.0;

    fajl = fopen( imya, "r" );
    if( fajl == NULL )
        return -1;
    while( schet < maks )
    {
        scan_res = fscanf( fajl, "%lf", &tek );
        if( scan_res == -1 )
            break;
        if( scan_res != 1 )
        {
            fclose( fajl );
            return -2;
        }
        mas_arg[schet] = tek;
        schet++;
    } // while
    fclose( fajl );
    return ( schet == 0 ) ? -3 : schet;
}

/*------------------------------------------------------------------
 * Записывает таблицу значений (x и f(x)) в текстовый файл.
 *----------------------------------------------------------------*/
int pisat_fajl( char imya[], double mas_x[], double mas_y[],
                int razmer, char f_buk )
{
    FILE *fajl = NULL;
    int i = 0;

    if( razmer <= 0 )
        return -1;
    fajl = fopen( imya, "w" );
    if( fajl == NULL )
        return -2;
    fprintf( fajl, "        x         |       %c(x)\n", f_buk );
    fprintf( fajl, "------------------+------------------\n" );
    for( i = 0; i < razmer; i++ )
    {
        if( fprintf( fajl, "%17.4lf | %16.6lf\n",
                     mas_x[i], mas_y[i] ) < 0 )
        {
            fclose( fajl );
            return -2;
        }
    } // for
    fclose( fajl );
    return 1;
}