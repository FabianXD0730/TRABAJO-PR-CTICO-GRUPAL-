#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

struct SlotKey {
    uint32_t index;
    uint32_t generation;
};

template <typename T>
class SlotMap {
private:
    struct Slot {
        T value{};
        uint32_t generation = 1;
        bool occupied = false;
        uint32_t next_free = UINT32_MAX;
    };

    std::vector<Slot> slots;
    uint32_t free_head = UINT32_MAX;
    size_t active_count = 0;

public:
    explicit SlotMap(size_t initial_capacity = 8) {
        slots.reserve(initial_capacity);
    }

    SlotKey insert(const T& val) {
        uint32_t idx;
        if (free_head != UINT32_MAX) {
            idx = free_head;
            free_head = slots[idx].next_free;
            slots[idx].value = val;
            slots[idx].occupied = true;
            slots[idx].next_free = UINT32_MAX;
        } else {
            idx = static_cast<uint32_t>(slots.size());
            Slot s;
            s.value = val;
            s.generation = 1;
            s.occupied = true;
            s.next_free = UINT32_MAX;
            slots.push_back(s);
        }
        active_count++;
        return SlotKey{idx, slots[idx].generation};
    }

    bool erase(SlotKey key) {
        if (key.index >= slots.size()) return false;
        Slot& s = slots[key.index];
        if (!s.occupied || s.generation != key.generation) return false;

        s.occupied = false;
        s.generation++;
        s.next_free = free_head;
        free_head = key.index;
        active_count--;
        return true;
    }

    T* get(SlotKey key) {
        if (key.index >= slots.size()) return nullptr;
        Slot& s = slots[key.index];
        if (!s.occupied || s.generation != key.generation) return nullptr;
        return &s.value;
    }

    void destroy() {
        slots.clear();
        slots.shrink_to_fit();
        free_head = UINT32_MAX;
        active_count = 0;
    }

    void visualize(const std::string& label) const {
        const char* RESET  = "\033[0m";
        const char* GREEN  = "\033[1;32m";
        const char* RED    = "\033[1;31m";
        const char* CYAN   = "\033[1;36m";
        const char* YELLOW = "\033[1;33m";

        std::cout << CYAN << "=== SlotMap [" << label << "] | Activos: "
                  << active_count << " / Slots: " << slots.size()
                  << " | FreeHead: "
                  << (free_head == UINT32_MAX ? -1 : static_cast<int>(free_head))
                  << " ===\n" << RESET;

        if (slots.empty()) {
            std::cout << YELLOW << "  (Memoria vacia / destruida)\n\n" << RESET;
            return;
        }

        for (size_t i = 0; i < slots.size(); ++i) {
            const Slot& s = slots[i];
            if (s.occupied) {
                std::cout << GREEN << "  [Slot " << i << " | OCUPADO | Gen " << s.generation
                          << "] Valor: " << s.value << RESET << "\n";
            } else {
                std::cout << RED << "  [Slot " << i << " | LIBRE   | Gen " << s.generation
                          << "] NextFree: "
                          << (s.next_free == UINT32_MAX ? -1 : static_cast<int>(s.next_free))
                          << RESET << "\n";
            }
        }
        std::cout << "\n";
    }
};

int main() {
    SlotMap<std::string> map;

    SlotKey k0 = map.insert("Proceso_Kernel");
    SlotKey k1 = map.insert("Driver_Red");
    SlotKey k2 = map.insert("Gestor_Memoria");
    map.visualize("1. Insercion inicial (3 elementos)");

    map.erase(k1);
    map.visualize("2. Tras erase(k1) - Slot 1 liberado e incrementa generacion");

    SlotKey k3 = map.insert("Scheduler_CPU");
    map.visualize("3. Tras insert(k3) - Reutiliza Slot 1 con Gen 2");

    std::cout << "Prueba get(k1 vieja): "
              << (map.get(k1) ? *map.get(k1) : "nullptr (clave invalida, protege contra dangling access)") << "\n";
    std::cout << "Prueba get(k3 nueva): "
              << (map.get(k3) ? *map.get(k3) : "nullptr") << "\n";

    map.destroy();
    map.visualize("4. Tras destroy() - Memoria liberada");
    return 0;
}
