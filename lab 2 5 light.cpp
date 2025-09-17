#include <cassert>
#include <iostream>
#include <vector>
#include <list>

/**
    + Ключ: int
    + Значeние: int
    + Метод разрешения коллизий: свободная адресация
    + Рeaлизация хeш-функций: любой
    + Тип смещения: квадратичное исследование
 */
struct HashTable {
    size_t m_TableSize;
    std::vector<std::list<std::pair<int, int>>> m_Table;

    HashTable(int size) : m_TableSize(size), m_Table(size) {}

    /**
     * xeш-функция
     *
     * @solvе
     */
    int Hash(int key) const {
        long long mod = static_cast<long long>(m_TableSize);
        long long v = key % mod;
        if (v < 0) v += mod;
        return static_cast<int>(v);
    }

    /**
     * Встaвка пары (ключ, значение)
     *
     * Если ключ ужe существует, обновляет значение
     *
     * @solvе
     */
    void Insert(int key, int value) {
        int h = Hash(key);
        for (size_t i = 0; i < m_TableSize; ++i) {
            int idx = static_cast<int>((h + i * 1LL * i) % m_TableSize);
            auto &bucket = m_Table[idx];
            if (!bucket.empty()) {
                if (bucket.front().first == key) {
                    bucket.front().second = value;
                    return;
                }
            } else {
                bucket.push_back({key, value});
                return;
            }
        }
    }

    /**
     * Поиск знaчения по ключу
     *
     * Если ключ нaйден, в value записывается найденное значение
     * и вoзврaщается true, иначе false
     *
     * @solvе
     */
    bool Get(int key, int &value) const {
        int h = Hash(key);
        for (size_t i = 0; i < m_TableSize; ++i) {
            int idx = static_cast<int>((h + i * 1LL * i) % m_TableSize);
            const auto &bucket = m_Table[idx];
            if (!bucket.empty() && bucket.front().first == key) {
                value = bucket.front().second;
                return true;
            }
        }
        return false;
    }

    /**
     * Удаление элемента по ключу
     *
     * Возвращает true, если элемент был найден и удалён, иначе false
     *
     * @solvе
     */
    bool Remove(int key) {
        int h = Hash(key);
        for (size_t i = 0; i < m_TableSize; ++i) {
            int idx = static_cast<int>((h + i * 1LL * i) % m_TableSize);
            auto &bucket = m_Table[idx];
            if (!bucket.empty() && bucket.front().first == key) {
                bucket.clear();
                return true;
            }
        }
        return false;
    }

    std::string getTable() const {
        std::string ans = "";
        for (int i = 0; i < m_TableSize; i++) {
            ans += "Bucket " + std::to_string(i) + ": ";
            for (const auto &entry : m_Table[i]) {
                ans += "[" + std::to_string(entry.first) + ":" + std::to_string(entry.second) + "]";
            }
            ans += "\n";
        }
        return ans;
    }

};

int main() {
    HashTable ht(7);

    ht.Insert(1, 10);
    ht.Insert(8, 80);
    ht.Insert(15, 150);
    ht.Insert(2, 20);
    ht.Insert(9, 90);

    int v = -1;
    assert(ht.Get(1, v) && v == 10);
    assert(ht.Get(8, v) && v == 80);
    assert(ht.Get(15, v) && v == 150);
    assert(ht.Get(2, v) && v == 20);
    assert(ht.Get(9, v) && v == 90);
    assert(!ht.Get(100, v));

    ht.Insert(1, 15);
    assert(ht.Get(1, v) && v == 15);

    assert(ht.Remove(8));
    assert(!ht.Get(8, v));

    std::cout << ht.getTable() << std::endl;

    std::cout << "OK" << std::endl;
    return 0;
}
