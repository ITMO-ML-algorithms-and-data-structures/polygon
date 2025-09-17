// "Войны кланов":
#include <vector>
#include <algorithm>

class ClansDSU {
public:
    explicit ClansDSU(int n)
        : parent(n), sz(n, 1), members(n)
    {
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
            members[i].push_back(i); // для опционального disband/members()
        }
    }

    // Найти представителя клана пользователя u
    int find(int u) {
        if (parent[u] == u) return u;
        return parent[u] = find(parent[u]); // компрессия пути
    }

    // В одном ли клане два пользователя
    bool same(int u, int v) { return find(u) == find(v); }

    // Объединить кланы пользователей u и v, вернуть новый корень
    int unite(int u, int v) {
        int a = find(u), b = find(v);
        if (a == b) return a;
        if (sz[a] < sz[b]) std::swap(a, b); // a — больший
        // привязываем b к a
        parent[b] = a;
        sz[a] += sz[b];

        // --- поддержка списков участников (опционально) ---
        // small-to-large: переносим меньший список в больший — суммарно O(n log n)
        if (members[b].size() > members[a].size()) std::swap(members[a], members[b]);
        for (int x : members[b]) {
            parent[x] = a;                  // ускоряет дальнейшие find до компрессии
            members[a].push_back(x);
        }
        members[b].clear();
        // ---------------------------------------------------
        return a;
    }

    // Размер клана пользователя u
    int clan_size(int u) { return sz[find(u)]; }

    // Список участников клана пользователя u (опционально; валиден для чтения)
    const std::vector<int>& clan_members(int u) { return members[find(u)]; }

    // Опционально: распустить клан пользователя u (каждый участник снова сам по себе)
    // Сложность O(|clan|)
    void disband_by_user(int u) {
        int r = find(u);
        auto list = members[r];     // копия, чтобы безопасно итерироваться
        for (int x : list) {
            parent[x] = x;
            sz[x] = 1;
            members[x].clear();
            members[x].push_back(x);
        }
        members[r].clear();
        sz[r] = 1; // r сам стал синглтоном (уже настроен в цикле, строка не критична)
    }

private:
    std::vector<int> parent;
    std::vector<int> sz;
    std::vector<std::vector<int>> members; // хранится только у корней; у не-корней — пусто
};
