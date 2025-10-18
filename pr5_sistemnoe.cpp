// pr5_sistemnoe.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include<list>


class DoublyLinkedList 
{
    struct Node {

        int data;
        Node* next;
        Node* prev;

        Node(int value)
        {
            data = value;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node* head;
    Node* tail;
   


public:  DoublyLinkedList() : head(nullptr), tail(nullptr) {}
      
      ~DoublyLinkedList()
      {
          while (head != nullptr)
          {
              Pop_front();
          }
      }

    //в начало списка
    void Push_front(int value)
    {
        Node* node1 = new Node(value);
        if (head == nullptr)
        {
            head = node1;
            tail = node1;
        }
        else {
            node1->next= head;
            head->prev = node1;
            head = node1;
        }
       
    }
    //в конец списка
    void Push_back(int value)
    {
        Node* node1 = new Node(value);
        if (tail == nullptr)
        {
            head = node1;
            tail = node1;
        }
        else {
            tail->next = node1;
            node1->prev = tail;
            tail = node1;
        }
       
    }
    //удаление с начала списка
    void Pop_front()
    {
        if (head == nullptr)
        {
            std::cout << "Пустой список"<<std::endl;
            return;
        }
        else if (tail == head)
        {
            delete head;
            tail = head = nullptr;
        }
        else
        {
            Node* temp = head;
            head = head->next;
            head->prev = nullptr;
            delete temp;
        }
       
    }
    //удаление с конца списка
    void Pop_back()
    {
        if (tail == nullptr) {
            std::cout << "Пустой список" << std::endl;
            return;
        }
        // Один элемент
        if (head == tail) {
            delete tail;
            head = tail = nullptr;
        }
        else
        {
            Node* temp = tail;
            tail = tail->prev;
            tail->next = nullptr;
            delete temp;
        }
        
    }
    //вывод списка на экран
    void Display()
    {
        Node* tec = head;
        while (tec != nullptr)
        {
            std::cout << tec->data << " ";
            tec = tec->next;
        }
        std::cout << std::endl;
    }
    void Sort()
    {
        if (head == nullptr || head->next == nullptr) {
            return; // Список пуст или состоит из одного элемента
        }

        bool otm;
        do
        {
            otm = false;
            Node* element = head;

            while (element->next != nullptr)
            {
                if (element->data > element->next->data)
                {
                    // Обмен значениями
                    int temp = element->data;
                    element->data = element->next->data;
                    element->next->data = temp;

                    otm = true; // Установим отметку, что произошел обмен
                }
                element = element->next; // Переход к следующему узлу
            }
        } while (otm); // Продолжаем, пока есть обмены
    }
    
    void Remove()
    {
        if (head == nullptr) return;

        Node* tec = head;

        while (tec != nullptr && tec->next != nullptr) {
            Node* next2 = tec->next;

            while (next2 != nullptr) {
                if (next2->data == tec->data) {
                    // Сохраняем следующий элемент перед удалением
                    Node* next_el = next2->next;

                    // Обновляем связи
                    if (next2->prev != nullptr) {
                        next2->prev->next = next2->next;
                    }
                    if (next2->next != nullptr) {
                        next2->next->prev = next2->prev;
                    }

                    // Обновляем head и tail если нужно
                    if (next2 == head) {
                        head = next2->next;
                    }
                    if (next2 == tail) {
                        tail = next2->prev;
                    }
                    // Удаляем элемент
                    delete next2;
                    next2 = next_el;
                }
                else {
                    next2 = next2->next;
                }
            }
            tec = tec->next;
        }
    }
};


int main()
{
    setlocale(0, "rus");
    DoublyLinkedList list;
    int menu;
    int value;
    do
    {
        std::cout << "\n Выберите действие" << std::endl;
        std::cout << "1. Добавить элемент в начало" << std::endl;
        std::cout << "2. Добавить элемент в конец" << std::endl;
        std::cout << "3. Удалить элемент с начала" << std::endl;
        std::cout << "4. Удалить элемент с конца" << std::endl;
        std::cout << "5. Отобразить список" << std::endl;
        std::cout << "6. Сортировать список" << std::endl;
        std::cout << "7. Удалить дубликаты" << std::endl;
        std::cout << "8. Выйти" << std::endl;
        std::cin >> menu;
        switch (menu) {
        case 1:
            std::cout << "Введите значение для добавления в начало: ";
            std::cin >> value;
            list.Push_front(value);
            break;

        case 2:
            std::cout << "Введите значение для добавления в конец: ";
            std::cin >> value;
            list.Push_back(value);
            break;

        case 3:
            list.Pop_front();
            break;

        case 4:
            list.Pop_back();
            break;

        case 5:
            list.Display();
            break;

        case 6:
            list.Sort();
            break;

        case 7:
            list.Remove();
            break;

        case 8:
            break;

        default:
            std::cout << "Нужно число от 1 до 8" << std::endl;
            break;
        }
    } while (menu != 8);
    return 0;


}

