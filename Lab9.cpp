#include <iostream>
#include <vector>
#include <string>
#include <iomanip> 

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
auto groupStats(T *arr,int n, KeyFunc keyFunc, ValueFunc valueFunc){
    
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
                if (valueFunc(arr[i]) < valueFunc(groups[j].minElem)) {
                    groups[j].minElem = arr[i];
                }
                if (valueFunc(arr[i]) > valueFunc(groups[j].maxElem)) {
                    groups[j].maxElem = arr[i];
                }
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
class Photo{
    std::string filename;
    std::string type;
    int sizeMB;

    public:
        Photo() : filename(""), type(""), sizeMB(0.0) {}
        Photo(std::string name, std::string type, int size): filename(name), type(type), sizeMB(size) {}


        int getSize() const { return sizeMB; }
        std::string getFilename() const { return filename; }
        std::string getType() const  { return type; }


        friend std::ostream& operator<<(std::ostream& os, const Photo& p);
};

std::ostream& operator<<(std::ostream& os, const Photo& p) {
    os << p.filename << "(" << p.sizeMB << "MB)";
    return os;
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

  /////////////////////////
  Photo arrPhoto[] = {Photo("img1.jpg", "jpg", 5), Photo("img2.raw", "raw", 22), Photo("img3.png", "png", 3), Photo("img4.jpg", "jpg", 4), Photo("img5.raw", "raw", 16),  Photo("img6.jpg", "jpg", 1)};
  int nPhoto = 6;

    auto photoGroups = groupStats(
        arrPhoto, nPhoto,
        [](const Photo& p) { return p.getType(); },
        [](const Photo& p) { return p.getSize(); }
    );
    printGroups(photoGroups);

}
