#include <iostream>
#include <string>
using namespace std;

class MenuArray {
private:
    string items[5] = {"Burger", "Pizza", "Coffee", "Sandwich", "Fries"};
    int prices[5] = {350, 800, 200, 250, 150};

public:
    void displayMenu() {
        cout << "\n--- CAFE MENU ---\n";
        for (int i = 0; i < 5; i++) {
            cout << i + 1 << ". " << items[i] << " - Rs. " << prices[i] << endl;
        }
    }

    string getItemName(int index) {
        if (index >= 1 && index <= 5) return items[index - 1];
        return "Invalid";
    }
};

class OrderQueue {
private:
    string queue[10];
    int front = -1, rear = -1;

public:
    void enqueue(string order) {
        if (rear == 9) {
            cout << "Order queue is full!\n";
            return;
        }
        if (front == -1) front = 0;
        queue[++rear] = order;
        cout << "Order added to queue: " << order << endl;
    }

    string dequeue() {
        if (front == -1 || front > rear) return "";
        return queue[front++];
    }

    void display() {
        cout << "\n--- PENDING ORDERS (QUEUE) ---\n";
        if (front == -1 || front > rear) {
            cout << "No pending orders.\n";
            return;
        }
        for (int i = front; i <= rear; i++) {
            cout << "- " << queue[i] << endl;
        }
    }
};

struct Node {
    string orderName;
    Node* next;
};

class ReadyLinkedList {
private:
    Node* head = NULL;

public:
    void addReadyOrder(string order) {
        Node* newNode = new Node();
        newNode->orderName = order;
        newNode->next = head;
        head = newNode;
        cout << "Order is READY for pickup: " << order << endl;
    }

    void display() {
        cout << "\n--- READY ORDERS (LINKED LIST) ---\n";
        if (head == NULL) {
            cout << "No ready orders.\n";
            return;
        }
        Node* temp = head;
        while (temp != NULL) {
            cout << "* " << temp->orderName << endl;
            temp = temp->next;
        }
    }
};

class CancelledStack {
private:
    string stack[10];
    int top = -1;

public:
    void push(string order) {
        if (top == 9) return;
        stack[++top] = order;
        cout << "Order cancelled & saved to history: " << order << endl;
    }

    string pop() {
        if (top == -1) return "";
        return stack[top--];
    }

    void display() {
        cout << "\n--- CANCELLED HISTORY (STACK) ---\n";
        if (top == -1) {
            cout << "No cancelled orders.\n";
            return;
        }
        for (int i = top; i >= 0; i--) {
            cout << "# " << stack[i] << endl;
        }
    }
};

int main() {
    MenuArray menu;
    OrderQueue pending;
    ReadyLinkedList ready;
    CancelledStack cancelled;

    int choice, itemNo;

    do {
        cout << "\n=== CAFE ORDER SYSTEM ===\n";
        cout << "1. Show Menu (Array)\n";
        cout << "2. Place Order (Enqueue)\n";
        cout << "3. Prepare Next Order (Dequeue -> Linked List)\n";
        cout << "4. Cancel Next Order (Dequeue -> Stack)\n";
        cout << "5. Undo Last Cancel (Pop -> Queue)\n";
        cout << "6. Show All Statuses\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            menu.displayMenu();
        } else if (choice == 2) {
            menu.displayMenu();
            cout << "Select item number (1-5): ";
            cin >> itemNo;
            string item = menu.getItemName(itemNo);
            if (item != "Invalid") pending.enqueue(item);
            else cout << "Invalid item!\n";
        } else if (choice == 3) {
            string prepared = pending.dequeue();
            if (prepared != "") ready.addReadyOrder(prepared);
            else cout << "No pending orders to prepare.\n";
        } else if (choice == 4) {
            string canceledOrder = pending.dequeue();
            if (canceledOrder != "") cancelled.push(canceledOrder);
            else cout << "No pending orders to cancel.\n";
        } else if (choice == 5) {
            string restored = cancelled.pop();
            if (restored != "") {
                cout << "Restoring order: ";
                pending.enqueue(restored);
            } else {
                cout << "Nothing to undo.\n";
            }
        } else if (choice == 6) {
            pending.display();
            ready.display();
            cancelled.display();
        }
    } while (choice != 0);

    return 0;
}
