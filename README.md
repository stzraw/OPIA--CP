# Код курсового проекта, ПЗ-1
##### Выполнил - Быханов А.А | бИД - 262

```c
/*===========================================================================
 * Назначение: Программа анализа, табулирования и построения графиков
 *             функций Y(x) и V(x) (Курсовой проект / ПЗ-1, Вариант 3).
 * Автор:      студент гр. бИД-262 Быханов Александр Андреевич
 * Стандарт:   ISO C99
 *=========================================================================*/
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

// Макроопределения констант
#define EPSILON 1e-9
#define MAX_SHAGOV 10000
#define SHIRINA_GRAFIKA 60
#define VYSOTA_GRAFIKA 20

#define FUNKCIYA_Y 1
#define FUNKCIYA_V 2

#define OTREZOK 1
#define INTERVAL 2
#define POLUINTERVAL_LEVYJ 3
#define POLUINTERVAL_PRAVYJ 4

// Прототипы пользовательских функций
int ochistka_vvoda();
int proverka_odz( double x, int nomer_f );
int proverka_tochnosti( double x, int nomer_f );
double raschet_y( double x );
double raschet_v( double x );
double znachenie_funkcii( double x, int nomer_f );
int proverka_setki( double x1, double x2, double shag );
int nuzhno_pechatat_uzel( int indeks, double tek_x, double x2, int tip_int );
int simvol_grafika( double tek_x, int nomer_f, double min_y, double max_y, int stroka );

/*---------------------------------------------------------------------------
 * Главная функция программы.
 * Выполняет диалог с пользователем, ввод исходных данных и вывод результатов.
 * Параметры: нет.
 * Возвращает: 0 при успешном завершении работы программы.
 *-------------------------------------------------------------------------*/
int main()
{
    int punkt_menyu = 0;
    int kod_chteniya = 0;
    int nomer_f = 0;
    int tip_int = 0;
    int status_setki = 0;
    int vsego_shagov = 0;
    int shagov_grafika = 0;
    int i = 0;
    int stroka = 0;
    int stolbec = 0;
    int napechatano = 0;
    int est_tochki = 0;
    double x = 0.0;
    double x1 = 0.0;
    double x2 = 0.0;
    double shag = 0.0;
    double tek_x = 0.0;
    double rezultat = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;
    double shag_y = 0.0;
    double tek_y = 0.0;
    char imya_f = 'Y';

    setlocale( LC_ALL, "Russian" );

    puts( "=================================================================" );
    puts( " Программа анализа и визуализации функций Y(x) и V(x) (Вариант 3)" );
    puts( " Выполнил: студент гр. бИД-262 Быханов Александр Андреевич       " );
    puts( "=================================================================" );

    while( punkt_menyu != 6 )
    {
        puts( "\n-------------------- ГЛАВНОЕ МЕНЮ --------------------" );
        puts( "1. Вычислить значение функции Y(x) в заданной точке" );
        puts( "2. Вычислить значение функции V(x) в заданной точке" );
        puts( "3. Табулировать функцию Y(x) на заданном промежутке" );
        puts( "4. Табулировать функцию V(x) на заданном промежутке" );
        puts( "5. Построить график функции в консольном окне" );
        puts( "6. Выход из программы" );
        puts( "------------------------------------------------------" );
        printf( "Выберите режим работы (1-6): " );

        kod_chteniya = scanf( "%d", &punkt_menyu );
        if( kod_chteniya == EOF )
        {
            puts( "\nКонец потока ввода. Завершение работы." );
            return 0;
        }
        if( kod_chteniya != 1 )
        {
            puts( "Ошибка формата ввода. Требуется ввести целое число." );
            if( ochistka_vvoda() == EOF )
            {
                return 0;
            }
            continue;
        }
        if( ochistka_vvoda() == EOF && punkt_menyu == 6 )
        {
            puts( "Завершение работы программы." );
            return 0;
        }

        // Режимы 1 и 2: Вычисление функции в одной точке
        if( punkt_menyu == 1 || punkt_menyu == 2 )
        {
            nomer_f = ( punkt_menyu == 1 ) ? FUNKCIYA_Y : FUNKCIYA_V;
            imya_f = ( nomer_f == FUNKCIYA_Y ) ? 'Y' : 'V';

            printf( "Введите значение аргумента x: " );
            kod_chteniya = scanf( "%lf", &x );
            if( kod_chteniya == EOF )
            {
                puts( "\nКонец потока ввода. Завершение работы." );
                return 0;
            }
            if( kod_chteniya != 1 || !isfinite( x ) )
            {
                puts( "Ошибка: введено некорректное или неконечное число." );
                if( ochistka_vvoda() == EOF )
                {
                    return 0;
                }
                continue;
            }
            ochistka_vvoda();

            if( !proverka_odz( x, nomer_f ) )
            {
                puts( "Ошибка: значение аргумента не входит в ОДЗ функции." );
            }
            else if( !proverka_tochnosti( x, nomer_f ) )
            {
                puts( "Ошибка точности: потеря значимости или переполнение при расчете." );
            }
            else
            {
                rezultat = znachenie_funkcii( x, nomer_f );
                printf( "Результат: %c(%.4lf) = %.6lf\n", imya_f, x, rezultat );
            }
        }
        // Режимы 3, 4 и 5: Табулирование и построение графика
        else if( punkt_menyu >= 3 && punkt_menyu <= 5 )
        {
            if( punkt_menyu == 5 )
            {
                printf( "Выберите функцию для графика (1 - Y(x), 2 - V(x)): " );
                kod_chteniya = scanf( "%d", &nomer_f );
                if( kod_chteniya == EOF )
                {
                    return 0;
                }
                if( kod_chteniya != 1 ||
                    ( nomer_f != FUNKCIYA_Y && nomer_f != FUNKCIYA_V ) )
                {
                    puts( "Ошибка: некорректный номер функции." );
                    if( ochistka_vvoda() == EOF )
                    {
                        return 0;
                    }
                    continue;
                }
                ochistka_vvoda();
            }
            else
            {
                nomer_f = ( punkt_menyu == 3 ) ? FUNKCIYA_Y : FUNKCIYA_V;
            }
            imya_f = ( nomer_f == FUNKCIYA_Y ) ? 'Y' : 'V';

            printf( "Введите начальное значение интервала x1: " );
            kod_chteniya = scanf( "%lf", &x1 );
            if( kod_chteniya == EOF )
            {
                return 0;
            }
            if( kod_chteniya != 1 )
            {
                puts( "Ошибка формата ввода начальной границы." );
                if( ochistka_vvoda() == EOF )
                {
                    return 0;
                }
                continue;
            }
            ochistka_vvoda();

            printf( "Введите конечное значение интервала x2: " );
            kod_chteniya = scanf( "%lf", &x2 );
            if( kod_chteniya == EOF )
            {
                return 0;
            }
            if( kod_chteniya != 1 )
            {
                puts( "Ошибка формата ввода конечной границы." );
                if( ochistka_vvoda() == EOF )
                {
                    return 0;
                }
                continue;
            }
            ochistka_vvoda();

            printf( "Введите шаг изменения аргумента h: " );
            kod_chteniya = scanf( "%lf", &shag );
            if( kod_chteniya == EOF )
            {
                return 0;
            }
            if( kod_chteniya != 1 )
            {
                puts( "Ошибка формата ввода шага." );
                if( ochistka_vvoda() == EOF )
                {
                    return 0;
                }
                continue;
            }
            ochistka_vvoda();

            status_setki = proverka_setki( x1, x2, shag );
            if( status_setki == -1 )
            {
                puts( "Ошибка: границы и шаг должны быть конечными числами." );
                continue;
            }
            else if( status_setki == -2 )
            {
                puts( "Ошибка: шаг должен быть строго положительным." );
                continue;
            }
            else if( status_setki == -3 )
            {
                puts( "Ошибка: начальная граница x1 больше конечной x2." );
                continue;
            }
            else if( status_setki == -4 )
            {
                puts( "Ошибка: шаг слишком мал или число точек превышает предел." );
                continue;
            }
            vsego_shagov = status_setki;

            // Ветка табулирования (пункты 3 и 4)
            if( punkt_menyu == 3 || punkt_menyu == 4 )
            {
                puts( "Выберите тип числового промежутка:" );
                puts( "  1 - замкнутый отрезок [x1, x2]" );
                puts( "  2 - открытый интервал (x1, x2)" );
                puts( "  3 - полуинтервал [x1, x2)" );
                puts( "  4 - полуинтервал (x1, x2]" );
                printf( "Ваш выбор (1-4): " );

                kod_chteniya = scanf( "%d", &tip_int );
                if( kod_chteniya == EOF )
                {
                    return 0;
                }
                if( kod_chteniya != 1 ||
                    tip_int < OTREZOK || tip_int > POLUINTERVAL_PRAVYJ )
                {
                    puts( "Ошибка: указан недопустимый тип промежутка." );
                    if( ochistka_vvoda() == EOF )
                    {
                        return 0;
                    }
                    continue;
                }
                ochistka_vvoda();

                napechatano = 0;
                printf( "\nРезультаты табулирования функции %c(x)\n", imya_f );
                puts( "+-----------------+--------------------+" );
                printf( "|        x        |        %c(x)        |\n", imya_f );
                puts( "+-----------------+--------------------+" );

                for( i = 0; i <= vsego_shagov; i++ )
                {
                    tek_x = x1 + i * shag;
                    if( tek_x > x2 )
                    {
                        tek_x = x2;
                    }
                    if( !nuzhno_pechatat_uzel( i, tek_x, x2, tip_int ) )
                    {
                        continue;
                    }

                    napechatano++;
                    if( !proverka_odz( tek_x, nomer_f ) )
                    {
                        printf( "| %15.4lf |   не определена    |\n", tek_x );
                    }
                    else if( !proverka_tochnosti( tek_x, nomer_f ) )
                    {
                        printf( "| %15.4lf |  ошибка точности   |\n", tek_x );
                    }
                    else
                    {
                        rezultat = znachenie_funkcii( tek_x, nomer_f );
                        printf( "| %15.4lf | %18.6lf |\n", tek_x, rezultat );
                    }
                } // for

                if( napechatano == 0 )
                {
                    puts( "| В выбранном промежутке нет узлов     |" );
                }
                puts( "+-----------------+--------------------+" );
            }
            // Ветка построения графика (пункт 5)
            else
            {
                shagov_grafika = vsego_shagov + 1;
                if( shagov_grafika > SHIRINA_GRAFIKA )
                {
                    shagov_grafika = SHIRINA_GRAFIKA;
                }

                est_tochki = 0;
                min_y = 0.0;
                max_y = 0.0;

                for( stolbec = 0; stolbec < shagov_grafika; stolbec++ )
                {
                    tek_x = x1 + stolbec * shag;
                    if( tek_x > x2 )
                    {
                        tek_x = x2;
                    }
                    if( proverka_odz( tek_x, nomer_f ) &&
                        proverka_tochnosti( tek_x, nomer_f ) )
                    {
                        rezultat = znachenie_funkcii( tek_x, nomer_f );
                        if( !est_tochki || rezultat < min_y )
                        {
                            min_y = rezultat;
                        }
                        if( !est_tochki || rezultat > max_y )
                        {
                            max_y = rezultat;
                        }
                        est_tochki = 1;
                    }
                } // for

                if( !est_tochki )
                {
                    puts( "Функция не определена ни в одной точке интервала." );
                    continue;
                }

                if( fabs( max_y - min_y ) < EPSILON )
                {
                    max_y = min_y + 1.0;
                }

                shag_y = max_y / ( VYSOTA_GRAFIKA - 1 ) - min_y / ( VYSOTA_GRAFIKA - 1 );
                tek_y = max_y;

                printf( "\nГрафик функции %c(x) на участке [%.3lf; %.3lf]:\n",
                        imya_f, x1, x1 + ( shagov_grafika - 1 ) * shag );

                for( stroka = 0; stroka < VYSOTA_GRAFIKA; stroka++ )
                {
                    printf( "%10.3lf |", tek_y );
                    for( stolbec = 0; stolbec < shagov_grafika; stolbec++ )
                    {
                        tek_x = x1 + stolbec * shag;
                        if( tek_x > x2 )
                        {
                            tek_x = x2;
                        }
                        printf( "%c", simvol_grafika( tek_x, nomer_f,
                                                      min_y, max_y, stroka ) );
                    } // for
                    printf( "\n" );
                    tek_y -= shag_y;
                } // for

                printf( "           +" );
                for( stolbec = 0; stolbec < shagov_grafika; stolbec++ )
                {
                    printf( "-" );
                }
                printf( "> x\n" );
                printf( "            x от %.3lf до %.3lf (шаг %.3lf)\n",
                        x1, x1 + ( shagov_grafika - 1 ) * shag, shag );

                if( vsego_shagov + 1 > SHIRINA_GRAFIKA )
                {
                    puts( "Примечание: показаны первые 60 точек по ширине окна." );
                }
            }
        }
        else if( punkt_menyu == 6 )
        {
            puts( "Завершение работы программы." );
        }
        else
        {
            puts( "Ошибка: выбран несуществующий пункт меню. Повторите ввод." );
        }
    } // while

    return 0;
}

/*---------------------------------------------------------------------------
 * Очищает стандартный поток ввода до символа конца строки или конца файла.
 * Параметры: нет.
 * Возвращает: 1 при достижении '\n', либо EOF при завершении потока ввода.
 *-------------------------------------------------------------------------*/
int ochistka_vvoda()
{
    int simvol = 0;

    while( ( simvol = getchar() ) != '\n' && simvol != EOF )
    {
    }
    if( simvol == EOF )
    {
        return EOF;
    }
    return 1;
}

/*---------------------------------------------------------------------------
 * Проверяет принадлежность аргумента x математической ОДЗ функции.
 * Параметры:
 *   x       - проверяемое значение аргумента;
 *   nomer_f - номер функции (1 для Y(x), 2 для V(x)).
 * Возвращает: 1, если аргумент входит в ОДЗ, и 0 в противном случае.
 *-------------------------------------------------------------------------*/
int proverka_odz( double x, int nomer_f )
{
    double koren = 0.0;

    if( !isfinite( x ) )
    {
        return 0;
    }

    if( nomer_f == FUNKCIYA_Y )
    {
        if( x == 0.0 )
        {
            return 0;
        }
        koren = hypot( 1.0, x );
        if( !isfinite( koren ) || cos( koren ) == 0.0 )
        {
            return 0;
        }
        return 1;
    }
    else
    {
        // Точная математическая граница ОДЗ для V(x): x > -1
        if( x <= -1.0 )
        {
            return 0;
        }
        return 1;
    }
}

/*---------------------------------------------------------------------------
 * Проверяет численную устойчивость промежуточных операций и конечность итога.
 * Параметры:
 *   x       - значение аргумента (принадлежащее ОДЗ);
 *   nomer_f - номер функции (1 для Y(x), 2 для V(x)).
 * Возвращает: 1, если вычисление устойчиво и конечно, иначе 0.
 *-------------------------------------------------------------------------*/
int proverka_tochnosti( double x, int nomer_f )
{
    double koren = 0.0;
    double koren_5 = 0.0;
    double pod_log = 0.0;
    double itog = 0.0;

    if( !isfinite( x ) )
    {
        return 0;
    }

    if( nomer_f == FUNKCIYA_Y )
    {
        if( fabs( x ) < EPSILON )
        {
            return 0;
        }
        koren = hypot( 1.0, x );
        if( !isfinite( koren ) || fabs( cos( koren ) ) < EPSILON )
        {
            return 0;
        }
    }
    else
    {
        koren_5 = ( x < 0.0 ) ? -pow( fabs( x ), 0.2 ) : pow( x, 0.2 );
        pod_log = 1.0 + koren_5;
        if( !isfinite( koren_5 ) || pod_log <= 0.0 )
        {
            return 0;
        }
    }

    itog = znachenie_funkcii( x, nomer_f );
    if( !isfinite( itog ) )
    {
        return 0;
    }
    return 1;
}

/*---------------------------------------------------------------------------
 * Вычисляет значение первой функции: Y(x) = x * ln(x^4) - tg(sqrt(1 + x^2)).
 * Параметры:
 *   x - значение аргумента.
 * Возвращает: вещественное значение функции Y(x).
 *-------------------------------------------------------------------------*/
double raschet_y( double x )
{
    double x_v_4 = 0.0;
    double log_chast = 0.0;
    double tg_chast = 0.0;

    x_v_4 = pow( x, 4.0 );
    if( isfinite( x_v_4 ) && x_v_4 > 0.0 )
    {
        log_chast = x * log( x_v_4 );
    }
    else
    {
        log_chast = 4.0 * x * log( fabs( x ) );
    }

    tg_chast = tan( hypot( 1.0, x ) );
    return log_chast - tg_chast;
}

/*---------------------------------------------------------------------------
 * Вычисляет значение второй функции: V(x) = 0.25*ln(1 + x^(1/5)) + cos^2(phi(x)+1).
 * Параметры:
 *   x - значение аргумента.
 * Возвращает: вещественное значение функции V(x).
 *-------------------------------------------------------------------------*/
double raschet_v( double x )
{
    double koren_5 = 0.0;
    double phi = 0.0;
    double kosinus = 0.0;

    if( x < 0.0 )
    {
        koren_5 = -pow( fabs( x ), 0.2 );
    }
    else
    {
        koren_5 = pow( x, 0.2 );
    }

    if( x < 1.0 )
    {
        phi = x * x;
    }
    else
    {
        phi = x + 1.0;
    }

    kosinus = cos( phi + 1.0 );
    return 0.25 * log( 1.0 + koren_5 ) + kosinus * kosinus;
}

/*---------------------------------------------------------------------------
 * Вызывает нужную функцию расчета в зависимости от переданного номера.
 * Параметры:
 *   x       - значение аргумента;
 *   nomer_f - номер функции (1 для Y(x), 2 для V(x)).
 * Возвращает: вычисленное значение выбранной функции.
 *-------------------------------------------------------------------------*/
double znachenie_funkcii( double x, int nomer_f )
{
    if( nomer_f == FUNKCIYA_Y )
    {
        return raschet_y( x );
    }
    return raschet_v( x );
}

/*---------------------------------------------------------------------------
 * Проверяет корректность границ интервала, шага и вычисляет число шагов.
 * Параметры:
 *   x1   - начальная граница интервала;
 *   x2   - конечная граница интервала;
 *   shag - шаг изменения аргумента.
 * Возвращает: число шагов (>= 0) при успехе или отрицательный код ошибки.
 *-------------------------------------------------------------------------*/
int proverka_setki( double x1, double x2, double shag )
{
    double dlina = 0.0;
    double chislo_shagov = 0.0;

    if( !isfinite( x1 ) || !isfinite( x2 ) || !isfinite( shag ) )
    {
        return -1;
    }
    if( shag <= 0.0 )
    {
        return -2;
    }
    if( x1 > x2 )
    {
        return -3;
    }
    if( x1 < x2 && ( x1 + shag <= x1 || x2 - shag >= x2 ) )
    {
        return -4;
    }

    dlina = x2 - x1;
    if( !isfinite( dlina ) )
    {
        return -4;
    }

    chislo_shagov = floor( dlina / shag + EPSILON );
    if( !isfinite( chislo_shagov ) || chislo_shagov > (double)MAX_SHAGOV )
    {
        return -4;
    }

    return (int)chislo_shagov;
}

/*---------------------------------------------------------------------------
 * Проверяет, нужно ли печатать текущий узел сетки для выбранного промежутка.
 * Параметры:
 *   indeks  - номер текущего шага (от 0);
 *   tek_x   - текущая координата x;
 *   x2      - правая граница интервала;
 *   tip_int - тип промежутка (1 - отрезок, 2 - интервал, 3 и 4 - полуинтервалы).
 * Возвращает: 1, если узел входит в промежуток, и 0, если граница исключена.
 *-------------------------------------------------------------------------*/
int nuzhno_pechatat_uzel( int indeks, double tek_x, double x2, int tip_int )
{
    if( ( tip_int == INTERVAL || tip_int == POLUINTERVAL_PRAVYJ ) && indeks == 0 )
    {
        return 0;
    }
    if( ( tip_int == INTERVAL || tip_int == POLUINTERVAL_LEVYJ ) &&
        fabs( tek_x - x2 ) <= EPSILON * ( 1.0 + fabs( x2 ) ) )
    {
        return 0;
    }
    return 1;
}

/*---------------------------------------------------------------------------
 * Определяет символ ('*' или ' ') для текущей клетки консольного графика.
 * Параметры:
 *   tek_x   - абсцисса текущего столбца;
 *   nomer_f - номер функции (1 или 2);
 *   min_y   - минимальное значение функции на участке;
 *   max_y   - максимальное значение функции на участке;
 *   stroka  - индекс текущей строки экрана (от 0 до VYSOTA_GRAFIKA - 1).
 * Возвращает: код символа '*' при попадании графика в строку, иначе ' '.
 *-------------------------------------------------------------------------*/
int simvol_grafika( double tek_x, int nomer_f, double min_y, double max_y, int stroka )
{
    double y = 0.0;
    double shag_y = 0.0;
    int nuzhnaya_stroka = 0;

    if( !proverka_odz( tek_x, nomer_f ) || !proverka_tochnosti( tek_x, nomer_f ) )
    {
        return ' ';
    }

    y = znachenie_funkcii( tek_x, nomer_f );
    shag_y = max_y / ( VYSOTA_GRAFIKA - 1 ) - min_y / ( VYSOTA_GRAFIKA - 1 );
    if( shag_y <= 0.0 || !isfinite( shag_y ) )
    {
        return ' ';
    }

    nuzhnaya_stroka = (int)( ( max_y - y ) / shag_y + 0.5 );
    if( nuzhnaya_stroka == stroka )
    {
        return '*';
    }
    return ' ';
}
```

##### Вывод программы
```
Выберите режим работы (1-6): 1
Введите значение аргумента x: 1.0
Результат: Y(1.0000) = -6.334119
```
```
Выберите режим работы (1-6): 2
Введите значение аргумента x: -0.5
Результат: V(-0.5000) = -0.411688
```
```
Выберите режим работы (1-6): 2
Введите значение аргумента x: 2.0
Результат: V(2.0000) = 0.618466
```
```
Выберите режим работы (1-6): 3
Введите начальное значение интервала x1: -0.5
Введите конечное значение интервала x2: 0.5
Введите шаг изменения аргумента h: 0.5
Выберите тип числового промежутка:
  1 - замкнутый отрезок [x1, x2]
  2 - открытый интервал (x1, x2)
  3 - полуинтервал [x1, x2)
  4 - полуинтервал (x1, x2]
Ваш выбор (1-4): 1
Результаты табулирования функции Y(x)
+-----------------+--------------------+
|        x        |        Y(x)        |
+-----------------+--------------------+
|         -0.5000 |          -0.669346 |
|          0.0000 |   не определена    |
|          0.5000 |          -3.441934 |
+-----------------+--------------------+
```
