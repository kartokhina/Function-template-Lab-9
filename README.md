# Function-template-Lab-9
# Лабораторная работа 9. Шаблонные функции
ФИО: Картохина Виктория Алексеевна 

Группа: СКБ252


##  Задание
Реализовать шаблонную функцию:
groupStats(arr, n, keyFunc, valueFunc)
которая обрабатывает массив arr размера n и возвращает набор групп.
Группы определяются значением ключа keyFunc(x) для каждого элемента x.
Для каждой группы функция должна посчитать и сохранить:
1. key - ключ группы
2. count - количество элементов в группе
3. minElem - минимальный элемент группы (по оператору <)
4. maxElem - максимальный элемент группы (по оператору <)
5. sum - сумма значений valueFunc(x) по всем элементам группы
6. avg - среднее значение valueFunc(x) по группе

##  Требования к программе
• groupStats - шаблонная функция.

• keyFunc и valueFunc передаются как параметр (лямбда/функтор/указатель на 
функцию).

• Результат вернуть в виде std::vector<GroupInfo<...>>, где GroupInfo - ваша 
структура для хранения статистики одной группы.

## Ограничения
• Не использовать готовые функции группировки из библиотек.

• Минимум/максимум считать по оператору < для типа элемента массива.

• avg считать как sum / count (тип среднего должен быть вещественным)


##  Код программы

```cpp
#include <iostream>
#include <vector>
#include <string>

template<typename Key, typename Elem, typename SumType>
struct GroupInfo
{
    Key key;
    size_t count;
    Elem minElem;
    Elem maxElem;
    SumType sum;
    double avg;
};


template<typename T, typename KeyFunc,typename ValueFunc> 
auto groupStats(T *arr,int n,KeyFunc keyFunc, ValueFunc valueFunc){
    
    //Нужно определить тип взращаемого функции keyFunc и valueFunc
    using KeyType = decltype(keyFunc(arr[0]));
    using ValueType = decltype(valueFunc(arr[0]));

    //Прописываем только те поляБ тип которых завсисит от arr и функций
    std::vector<GroupInfo<KeyType, T, ValueType>> groups;
    
    
    for (int i = 0; i < n; i++){
        KeyType key = keyFunc(arr[i]);

        //Ищем группу с таким же ключем
        bool flag = false;
        for(size_t j = 0; j < groups.size(); j++){
            if (key == groups[j].key){
                groups[j].count++;
                if (arr[i] < groups[j].minElem) groups[j].minElem = arr[i];
                if (arr[i] > groups[j].maxElem) groups[j].maxElem = arr[i];
                groups[j].sum += valueFunc(arr[i]);
                groups[j].avg = static_cast<double>(groups[j].sum) / groups[j].count;

                flag = true;
                break;
            }
        }

        if(!flag){
            GroupInfo<KeyType, T, ValueType> group;
            group.key = key;
            group.count = 1;
            group.minElem = arr[i];
            group.maxElem = arr[i];
            group.sum = valueFunc(arr[i]);
            group.avg = valueFunc(arr[i]);

            groups.push_back(group);
        }

    }
    return groups;
}


template<typename Key, typename Elem, typename SumType>
void printGroups(std::vector<GroupInfo<Key, Elem, SumType>>& groups){
    std::cout << "key\tcount\tminElem\tmaxElem\tsum\tavg\n";

    for (auto& g : groups) {
        std::cout << g.key << "\t"
              << g.count << "\t"
              << g.minElem << "\t"
              << g.maxElem << "\t"
              << g.sum << "\t"
              << g.avg << "\n";
    }
    std::cout << "\n";

}


int intKey(int x) {return x % 10;}
int doubleKey(double x){
    if (x < 0) return 0;
    else if (0 <= x && x <= 10) return 1;
    return 2;
}

int main() {
    //[захват](параметры) { тело функции }
    int arrInt[] = {12, 25, 17, 30, 42, 35};
    int nInt = 6;

    auto intGroups = groupStats(arrInt, nInt, intKey, [](int x){return x;});
    printGroups(intGroups);

  /////////////////////////

    double arrDouble[] = {5.23, -11.122, 7.3, 30.1, 42.343, -35.87};
    int nDouble = 6;

    auto doubleGroups = groupStats(arrDouble, nDouble,  doubleKey, [](double x){return x;});
    printGroups(doubleGroups);

  /////////////////////////

    std::string arrStr[] = {"apple", "banana", "avocado", "cherry"};
    int nStr = 4;

    auto stringGroups = groupStats(
        arrStr, nStr, [](const std::string& s) { return s[0]; },
        [](const std::string& s) { return s.length(); }
    );
    printGroups(stringGroups);
}

```

## Выводит

```cpp
key     count   minElem maxElem sum     avg
2       2       12      42      54      27
5       2       25      35      60      30
7       1       17      17      17      17
0       1       30      30      30      30

key     count   minElem maxElem sum     avg
1       2       5.23    7.3     12.53   6.265
0       2       -35.87  -11.122 -46.992 -23.496
2       2       30.1    42.343  72.443  36.2215

key     count   minElem maxElem sum     avg
a       2       apple   avocado 12      6
b       1       banana  banana  6       6
c       1       cherry  cherry  6       6
 ```

##  Cсылка на репризиторий
Cсылка на репризиторий: https://github.com/kartokhina/Function-template-Lab-9

##  Вывод
В ходе выполнения лабораторной работы была создана программа на C++ с шаблонной функцией groupStats для группировки массива по ключу и вычисления статистики.
