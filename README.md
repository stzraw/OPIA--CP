# Код курсового проекта, ПЗ-1
##### Выполнил - Быханов А.А | бИД - 262

```c
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h> // для тестового запуска в консоли на домашнем пк
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>


#define EPSILON 1e-9
#define GRAPH_WIDTH 60
#define GRAPH_HEIGHT 20
#define CLIP_LIMIT 100.0

#define FUNC_Y 1
#define FUNC_V 2

#define INTERVAL_CLOSED 1
#define INTERVAL_OPEN 2
#define INTERVAL_LEFT_CLOSED 3
#define INTERVAL_RIGHT_CLOSED 4

#define MENU_CALC_Y 1
#define MENU_CALC_V 2
#define MENU_TAB_Y 3
#define MENU_TAB_V 4
#define MENU_PLOT 5
#define MENU_EXIT 6


typedef struct
{
    double start_x;
    double end_x;
    double step;
    int func_id;
    int interval_type;
} IntervalParams;


typedef struct
{
    double arg_x;
    double val_y;
    int is_valid;
} TabPoint;


int clear_input_buffer();
int check_domain( double arg_x, int func_id );
double calc_func_y( double arg_x );
double calc_func_v( double arg_x );
double evaluate_function( double arg_x, int func_id );
int validate_range( double start_x, double end_x, double step );
int read_interval_params( IntervalParams *params, int need_type );
int tabulate_function( IntervalParams params );
int plot_console_graph( IntervalParams params );

/*---------------------------------------------------------------------------
 * Главная функция программы.
 * Выполняет диалог с пользователем и вызывает расчетные функции.
 *-------------------------------------------------------------------------*/
int main()
{
    int menu_choice = 0;
    double input_x = 0.0;
    double result_val = 0.0;
    int target_func = 0;
    IntervalParams task_params;

    //setlocale( LC_ALL, "RUSSIAN" ); Использовать для запуска в обычных условиях
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001); // Для корректного отображения русских букв на домашнем пк


    puts( "=================================================================" );
    puts( " Программа анализа и визуализации функций Y(x) и V(x) (Вариант 3)" );
    puts( " Выполнил: студент гр. бИД-262 Быханов Александр Андреевич       " );
    puts( "=================================================================" );

    while( menu_choice != MENU_EXIT )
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

        if( scanf( "%d", &menu_choice ) != 1 )
        {
            puts( "Ошибка формата ввода. Требуется ввести целое число." );
            clear_input_buffer();
            continue;
        }
        clear_input_buffer();

        if( menu_choice == MENU_CALC_Y || menu_choice == MENU_CALC_V )
        {
            target_func = ( menu_choice == MENU_CALC_Y ) ? FUNC_Y : FUNC_V;
            printf( "Введите значение аргумента x: " );
            if( scanf( "%lf", &input_x ) != 1 )
            {
                puts( "Ошибка формата ввода. Требуется вещественное число." );
                clear_input_buffer();
                continue;
            }
            clear_input_buffer();

            if( check_domain( input_x, target_func ) )
            {
                result_val = evaluate_function( input_x, target_func );
                if( target_func == FUNC_Y )
                {
                    printf( "Результат: Y(%.4lf) = %.6lf\n", input_x, result_val );
                }
                else
                {
                    printf( "Результат: V(%.4lf) = %.6lf\n", input_x, result_val );
                }
            }
            else
            {
                puts( "Ошибка: значение аргумента не входит в ОДЗ функции." );
            }
        }
        else if( menu_choice == MENU_TAB_Y || menu_choice == MENU_TAB_V )
        {
            task_params.func_id = ( menu_choice == MENU_TAB_Y ) ? FUNC_Y : FUNC_V;
            if( read_interval_params( &task_params, 1 ) )
            {
                tabulate_function( task_params );
            }
        }
        else if( menu_choice == MENU_PLOT )
        {
            printf( "Выберите функцию для построения графика (1 - Y(x), 2 - V(x)): " );
            if( scanf( "%d", &task_params.func_id ) != 1 ||
                ( task_params.func_id != FUNC_Y && task_params.func_id != FUNC_V ) )
            {
                puts( "Ошибка: выбран некорректный номер функции." );
                clear_input_buffer();
                continue;
            }
            clear_input_buffer();

            if( read_interval_params( &task_params, 0 ) )
            {
                plot_console_graph( task_params );
            }
        }
        else if( menu_choice == MENU_EXIT )
        {
            puts( "Завершение работы программы." );
        }
        else
        {
            puts( "Ошибка: выбран несуществующий пункт меню. Повторите ввод." );
        }
    } 

    return 0;
}

/*---------------------------------------------------------------------------
 * Очищает стандартный поток ввода от некорректных символов до конца строки.
 * Возвращает 1 после завершения очистки.
 *-------------------------------------------------------------------------*/
int clear_input_buffer()
{
    int ch_code = 0;

    while( ( ch_code = getchar() ) != '\n' && ch_code != EOF )
    {
    }
    return 1;
}

/*---------------------------------------------------------------------------
 * Проверяет принадлежность аргумента arg_x области допустимых значений.
 * Возвращает 1, если аргумент входит в ОДЗ, и 0 в противном случае.
 *-------------------------------------------------------------------------*/
int check_domain( double arg_x, int func_id )
{
    double root_val = 0.0;

    if( func_id == FUNC_Y )
    {
        if( fabs( arg_x ) < EPSILON )
        {
            return 0;
        }
        root_val = sqrt( 1.0 + arg_x * arg_x );
        if( fabs( cos( root_val ) ) < EPSILON )
        {
            return 0;
        }
        return 1;
    }
    else
    {
        if( arg_x <= -1.0 + EPSILON )
        {
            return 0;
        }
        return 1;
    }
}

/*---------------------------------------------------------------------------
 * Вычисляет значение функции Y(x) = x * ln(x^4) - tg(sqrt(1 + x^2)).
 *-------------------------------------------------------------------------*/
double calc_func_y( double arg_x )
{
    double term_log = 0.0;
    double term_tan = 0.0;

    term_log = arg_x * log( pow( arg_x, 4.0 ) );
    term_tan = tan( sqrt( 1.0 + arg_x * arg_x ) );

    return term_log - term_tan;
}

/*---------------------------------------------------------------------------
 * Вычисляет значение функции V(x) = 0.25*ln(1 + x^(1/5)) + cos^2(phi(x)+1).
 *-------------------------------------------------------------------------*/
double calc_func_v( double arg_x )
{
    double fifth_root = 0.0;
    double phi_val = 0.0;
    double cos_val = 0.0;

    if( arg_x < 0.0 )
    {
        fifth_root = -pow( fabs( arg_x ), 0.2 );
    }
    else
    {
        fifth_root = pow( arg_x, 0.2 );
    }

    if( arg_x < 1.0 )
    {
        phi_val = arg_x * arg_x;
    }
    else
    {
        phi_val = arg_x + 1.0;
    }

    cos_val = cos( phi_val + 1.0 );

    return 0.25 * log( 1.0 + fifth_root ) + cos_val * cos_val;
}

/*---------------------------------------------------------------------------
 * Вызывает расчетную функцию в зависимости от переданного номера func_id.
 *-------------------------------------------------------------------------*/
double evaluate_function( double arg_x, int func_id )
{
    if( func_id == FUNC_Y )
    {
        return calc_func_y( arg_x );
    }
    else
    {
        return calc_func_v( arg_x );
    }
}

/*---------------------------------------------------------------------------
 * Проверяет корректность границ интервала и положительность шага.
 * Возвращает 1 при корректных данных и 0 при обнаружении ошибки.
 *-------------------------------------------------------------------------*/
int validate_range( double start_x, double end_x, double step )
{
    if( step <= EPSILON )
    {
        puts( "Ошибка: шаг изменения аргумента должен быть строго положительным." );
        return 0;
    }
    if( start_x > end_x )
    {
        puts( "Ошибка: начальная граница x1 не может превышать конечную границу x2." );
        return 0;
    }
    return 1;
}

/*---------------------------------------------------------------------------
 * Считывает с клавиатуры параметры интервала в структуру IntervalParams.
 * Возвращает 1 при успешном вводе всех параметров и 0 при ошибке.
 *-------------------------------------------------------------------------*/
int read_interval_params( IntervalParams *params, int need_type )
{
    printf( "Введите начальное значение интервала x1: " );
    if( scanf( "%lf", &params->start_x ) != 1 )
    {
        puts( "Ошибка формата ввода начальной границы." );
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();

    printf( "Введите конечное значение интервала x2: " );
    if( scanf( "%lf", &params->end_x ) != 1 )
    {
        puts( "Ошибка формата ввода конечной границы." );
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();

    printf( "Введите шаг изменения аргумента h: " );
    if( scanf( "%lf", &params->step ) != 1 )
    {
        puts( "Ошибка формата ввода шага." );
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();

    if( !validate_range( params->start_x, params->end_x, params->step ) )
    {
        return 0;
    }

    if( need_type )
    {
        puts( "Выберите тип числового промежутка:" );
        puts( "  1 - замкнутый отрезок [x1, x2]" );
        puts( "  2 - открытый интервал (x1, x2)" );
        puts( "  3 - полуинтервал [x1, x2)" );
        puts( "  4 - полуинтервал (x1, x2]" );
        printf( "Ваш выбор (1-4): " );

        if( scanf( "%d", &params->interval_type ) != 1 ||
            params->interval_type < INTERVAL_CLOSED ||
            params->interval_type > INTERVAL_RIGHT_CLOSED )
        {
            puts( "Ошибка: указан недопустимый тип промежутка." );
            clear_input_buffer();
            return 0;
        }
        clear_input_buffer();
    }
    else
    {
        params->interval_type = INTERVAL_CLOSED;
    }

    return 1;
}

/*---------------------------------------------------------------------------
 * Табулирует функцию на заданном промежутке и выводит таблицу значений.
 * Возвращает количество выведенных строк таблицы (или 0 при ошибке).
 *-------------------------------------------------------------------------*/
int tabulate_function( IntervalParams params )
{
    int total_steps = 0;
    int idx = 0;
    int printed_count = 0;
    double current_x = 0.0;
    TabPoint *table_data = NULL;
    char func_name = ( params.func_id == FUNC_Y ) ? 'Y' : 'V';

    total_steps = (int)floor( ( params.end_x - params.start_x ) / params.step + EPSILON );
    table_data = (TabPoint *)malloc( ( total_steps + 1 ) * sizeof( TabPoint ) );

    if( table_data == NULL )
    {
        puts( "Критическая ошибка: не удалось выделить динамическую память." );
        return 0;
    }

    printf( "\nРезультаты табулирования функции %c(x)\n", func_name );
    puts( "+-----------------+--------------------+" );
    printf( "|        x        |        %c(x)        |\n", func_name );
    puts( "+-----------------+--------------------+" );

    for( idx = 0; idx <= total_steps; idx++ )
    {
        current_x = params.start_x + idx * params.step;
        table_data[idx].arg_x = current_x;

        if( check_domain( current_x, params.func_id ) )
        {
            table_data[idx].val_y = evaluate_function( current_x, params.func_id );
            table_data[idx].is_valid = 1;
        }
        else
        {
            table_data[idx].val_y = 0.0;
            table_data[idx].is_valid = 0;
        }

        if( ( params.interval_type == INTERVAL_OPEN ||
              params.interval_type == INTERVAL_RIGHT_CLOSED ) && idx == 0 )
        {
            continue;
        }
        if( ( params.interval_type == INTERVAL_OPEN ||
              params.interval_type == INTERVAL_LEFT_CLOSED ) &&
            fabs( current_x - params.end_x ) < EPSILON )
        {
            continue;
        }

        printed_count++;
        if( table_data[idx].is_valid )
        {
            printf( "| %15.4lf | %18.6lf |\n",
                    table_data[idx].arg_x, table_data[idx].val_y );
        }
        else
        {
            printf( "| %15.4lf |   не определена    |\n",
                    table_data[idx].arg_x );
        }
    }

    if( printed_count == 0 )
    {
        puts( "| В выбранном промежутке нет узлов     |" );
    }
    puts( "+-----------------+--------------------+" );

    free( table_data );
    return printed_count;
}

/*---------------------------------------------------------------------------
 * Строит масштабированный график выбранной функции в консольном окне.
 * Возвращает количество отображенных точек (или 0 при ошибке).
 *-------------------------------------------------------------------------*/
int plot_console_graph( IntervalParams params )
{
    int points_count = 0;
    int valid_found = 0;
    int row_idx = 0;
    int col_idx = 0;
    int target_row = 0;
    double cur_x = 0.0;
    double cur_y = 0.0;
    double min_y = 0.0;
    double max_y = 0.0;
    double step_y = 0.0;
    double row_y = 0.0;
    TabPoint *plot_pts = NULL;
    char func_name = ( params.func_id == FUNC_Y ) ? 'Y' : 'V';

    plot_pts = (TabPoint *)malloc( GRAPH_WIDTH * sizeof( TabPoint ) );
    if( plot_pts == NULL )
    {
        puts( "Критическая ошибка: не удалось выделить память под график." );
        return 0;
    }

    for( cur_x = params.start_x;
         cur_x <= params.end_x + EPSILON && points_count < GRAPH_WIDTH;
         cur_x += params.step )
    {
        plot_pts[points_count].arg_x = cur_x;
        if( check_domain( cur_x, params.func_id ) )
        {
            cur_y = evaluate_function( cur_x, params.func_id );
            if( cur_y > CLIP_LIMIT )
            {
                cur_y = CLIP_LIMIT;
            }
            if( cur_y < -CLIP_LIMIT )
            {
                cur_y = -CLIP_LIMIT;
            }

            plot_pts[points_count].val_y = cur_y;
            plot_pts[points_count].is_valid = 1;

            if( !valid_found || cur_y < min_y )
            {
                min_y = cur_y;
            }
            if( !valid_found || cur_y > max_y )
            {
                max_y = cur_y;
            }
            valid_found = 1;
        }
        else
        {
            plot_pts[points_count].val_y = 0.0;
            plot_pts[points_count].is_valid = 0;
        }
        points_count++;
    } // for

    if( !valid_found )
    {
        puts( "Функция не определена ни в одной точке заданного интервала." );
        free( plot_pts );
        return 0;
    }

    if( fabs( max_y - min_y ) < EPSILON )
    {
        max_y = min_y + 1.0;
    }

    step_y = ( max_y - min_y ) / ( GRAPH_HEIGHT - 1 );
    row_y = max_y;

    printf( "\nГрафик функции %c(x) на участке [%.3lf; %.3lf]:\n",
            func_name,
            params.start_x,
            plot_pts[points_count - 1].arg_x );

    for( row_idx = 0; row_idx < GRAPH_HEIGHT; row_idx++ )
    {
        printf( "%9.3lf |", row_y );
        for( col_idx = 0; col_idx < points_count; col_idx++ )
        {
            if( plot_pts[col_idx].is_valid )
            {
                target_row = (int)( ( max_y - plot_pts[col_idx].val_y ) / step_y + 0.5 );
                if( target_row == row_idx )
                {
                    printf( "*" );
                }
                else
                {
                    printf( " " );
                }
            }
            else
            {
                printf( " " );
            }
        } // for
        printf( "\n" );
        row_y -= step_y;
    } // for

    printf( "          +" );
    for( col_idx = 0; col_idx < points_count; col_idx++ )
    {
        printf( "-" );
    }
    printf( "> x\n" );
    printf( "           x от %.3lf до %.3lf (шаг %.3lf)\n",
            params.start_x,
            plot_pts[points_count - 1].arg_x,
            params.step );

    if( cur_x <= params.end_x + EPSILON )
    {
        puts( "Примечание: достигнут предел ширины экрана (60 точек), "
              "остальные узлы скрыты." );
    }

    free( plot_pts );
    return points_count;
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
