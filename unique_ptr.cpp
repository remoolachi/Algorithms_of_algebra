#include <iostream>
#include <memory>
#include <string>

class List {
public:
    List() = default;
    ~List() = default; // Деструктор по умолчанию для unique_ptr сделает всё сам

    void push(int val){
        std::unique_ptr<Node> new_node = std::make_unique<Node>(val);
        new_node->next = std::move(head);
        head = std::move(new_node);
    }

    int pop() {
        if (!head){
            return -1;
        }

        int val = head -> value;
        head = std::move(head->next);

        return val;

    }
private:
    struct Node {
        int value;
        std::unique_ptr<Node> next;
        Node(int v) : value(v), next(nullptr) {}
    };
    std::unique_ptr<Node> head;
};

// НЕ МЕНЯЙТЕ КОД НИЖЕ
int main() {
    int n;
    if (!(std::cin >> n)) return 0;
    List list;
    for (int i = 0; i < n; ++i) {
        std::string cmd;
        std::cin >> cmd;
        if (cmd == "PUSH") {
            int x; std::cin >> x;
            list.push(x);
        } else if (cmd == "POP") {
            int res = list.pop();
            if (res == -1) std::cout << "EMPTY\n"; // Предполагаем, что значения положительные
            else std::cout << res << "\n";
        }
    }
}