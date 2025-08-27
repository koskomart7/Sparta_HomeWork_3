// main.cpp
#include "Inventory.h"
#include <string>

class Item 
{
private:
    std::string name_;
    int price_;
    
public:
    Item() : name_("Unknown"), price_(0) {}
    Item(const std::string& name, int price)
        : name_(name), price_(price) {}

    void PrintInfo() const
    {
        std::cout << "[이름: " << name_
                  << ", 가격: " << price_ << "G]" << std::endl;
    }

    int GetPrice() const { return price_; }
    std::string GetName() const { return name_; }
};

// 가격으로 아이템을 비교하는 함수
bool compareItemsByPrice(const Item& a, const Item& b)
{
    return a.GetPrice() < b.GetPrice();
}


int main() 
{
    std::cout << "=== Inventory 도전 기능 테스트 ===" << std::endl;

    // 1. 기본 인벤토리 생성 (용량 3)
    Inventory<Item> inv(3);
    
    // 2. 아이템 추가 테스트
    std::cout << "\n--- 아이템 추가 테스트 ---" << std::endl;
    inv.AddItem(Item("Health Potion", 50));
    inv.AddItem(Item("Magic Sword", 200));
    inv.AddItem(Item("Iron Shield", 100));
    inv.PrintAllItems();
    
    // 3. 자동 확장 테스트 (용량 초과시)
    std::cout << "\n--- 자동 확장 테스트 ---" << std::endl;
    inv.AddItem(Item("Fire Staff", 300));  // 용량 초과로 자동 확장
    inv.AddItem(Item("Leather Armor", 80));
    inv.PrintAllItems();
    std::cout << "현재 용량: " << inv.GetCapacity() << std::endl;

    // 4. 복사 생성자 테스트
    std::cout << "\n--- 복사 생성자 테스트 ---" << std::endl;
    Inventory<Item> inv2(inv);  // 복사 생성자 호출
    inv2.PrintAllItems();

    // 5. 대입 함수 테스트
    std::cout << "\n--- 대입 함수 테스트 ---" << std::endl;
    Inventory<Item> inv3(2);
    inv3.AddItem(Item("Basic Sword", 30));
    std::cout << "대입 전 inv3:" << std::endl;
    inv3.PrintAllItems();
    
    inv3.Assign(inv);  // 대입 함수 호출
    std::cout << "대입 후 inv3:" << std::endl;
    inv3.PrintAllItems();

    // 6. 수동 리사이즈 테스트
    std::cout << "\n--- 리사이즈 테스트 ---" << std::endl;
    inv3.Resize(10);
    std::cout << "리사이즈 후 용량: " << inv3.GetCapacity() << std::endl;

    // 7. 정렬 테스트
    std::cout << "\n--- 정렬 테스트 ---" << std::endl;
    std::cout << "정렬 전:" << std::endl;
    inv.PrintAllItems();
    
    inv.SortItems(compareItemsByPrice);
    
    std::cout << "가격 오름차순 정렬 후:" << std::endl;
    inv.PrintAllItems();

    // 8. 아이템 제거 테스트
    std::cout << "\n--- 아이템 제거 테스트 ---" << std::endl;
    inv.RemoveLastItem();
    inv.PrintAllItems();

    return 0;
}

