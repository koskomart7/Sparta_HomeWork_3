// Inventory.h
#ifndef INVENTORY_H
#define INVENTORY_H

#include <iostream>
#include <algorithm>
using std::cout;
using std::endl;

template <typename T>
class Inventory {
private:
    T* pItems_;        // 아이템 객체들을 저장할 동적 배열
    int capacity_;     // 최대 저장 용량
    int size_;         // 현재 저장된 아이템 개수

public:
    // 생성자: capacity 기본값은 10
    explicit Inventory(int capacity = 10)
        : capacity_(capacity > 0 ? capacity : 1), size_(0)
    {
        pItems_ = new T[capacity_];
    }

    //복사 생성자 (깊은 복사)
    Inventory(const Inventory<T>& other)
    {
        capacity_ = other.capacity_;
        size_ = other.size_;
        pItems_ = new T[capacity_];
        for (int i = 0; i < size_; ++i)
        {
            pItems_[i] = other.pItems_[i];
        }
        std::cout << "인벤토리 복사 완료" << std::endl;
    }

    // 소멸자: 동적 배열 해제 및 포인터 초기화
    ~Inventory() {
        delete[] pItems_;
        pItems_ = nullptr;
    }

    // 대입 함수 (깊은 복사)
    void Assign(const Inventory<T>& other)
    {
        if (this != &other) // 자기 자신과의 대입방지
        {
            delete[] pItems_;   // 기존 메모리 해제

            // 새로운 값들로 설정 
            capacity_ = other.capacity_;
            size_ = other.size_;
            pItems_ = new T[capacity_];

            for (int i = 0; i < size_; ++i)
            {
                pItems_[i] = other.pItems_[i];
            }
            std::cout << "인벤토리 대입 완료" << std::endl;
        }
    }
    
    // 아이템 추가 -> 향상된 아이템 추가 (자동 확장 기능)
    void AddItem(const T& item) {
        if (size_ < capacity_)
        {
            pItems_[size_] = item;
            ++size_;
        } else {
            //인벤토리가 꽉 찬 경우 용량을 2배로 확장 
            cout << "인벤토리가 꽉 찼습니다! 용량을 확장합니다." << endl;
            Resize(capacity_*2);
            pItems_[size_] = item;
            ++size_;
        }
    }

    // 마지막 아이템 제거
    void RemoveLastItem() {
        if (size_ > 0) {
            --size_;
        } else {
            cout << "인벤토리가 비어있습니다." << endl;
        }
    }

    //인벤토리 크기 조정
    void Resize(int newCapacity)
    {
        if (newCapacity <= 0)
        {
            std::cout << "잘못된 용량입니다. 용량은 1 이상이여야 합니다." << std::endl;
            return;
        }

        // 새로운 배열 생성
        T* newItems = new T[newCapacity];

        //기존 데이터 복사 ( 새 용량과 현재 크기 중 작은 값만큼 )
        int copySize = (newCapacity < size_) ? newCapacity : size_;
        for (int i = 0; i < copySize; ++i)
        {
            newItems[i] = pItems_[i];
        }

        //기존 메모리 해제
        delete[] pItems_;

        // 새로운 설정 적용
        pItems_ = newItems;
        capacity_ = newCapacity;

        //크기가 줄어든 경우 size_ 조정
        if (size_ > newCapacity)
        {
            size_ = newCapacity;
        }

        std::cout << "인벤토리 크기가" << capacity_ <<"로 변경되었습니다."<<std::endl;
    }
    
    // 아이템 정렬 (가격 오름차순)
    template <typename CompareFunc>
    void SortItems(CompareFunc compare)
    {
        if (size_ > 1)
        {
            std::sort(pItems_, pItems_ + size_, compare);
            std::cout << "아이템 정렬이 완료되었습니다." << std::endl;
        }
    }
    
    // 현재 아이템 개수 반환
    int GetSize() const {
        return size_;
    }

    // 최대 용량 반환
    int GetCapacity() const {
        return capacity_;
    }

    // 모든 아이템 정보 출력
    void PrintAllItems() const {
        if (size_ == 0) {
            cout << "(비어있음)" << endl;
        } else {
            std::cout << "=== 인벤토리 내용 (총 " << size_ << "개) ===" << std::endl;
            for (int i = 0; i < size_; ++i) {
                std::cout << i +1 << ". ";
                pItems_[i].PrintInfo();
            }
        }
    }

    // 특정 인덱스의 아이템 접근 (안전한 접근)
    T* GetItem(int index) {
        if (index >= 0 && index < size_)
        {
            return &pItems_[index];
        }
        return nullptr;
    }
    
    // 복사 생성자와 대입 연산자 삭제하여 얕은 복사를 방지
    /*Inventory(const Inventory&) = delete;
    Inventory& operator=(const Inventory&) = delete;*/

    //-> 복사 대입 연산자 (선택적으로 구현)
    Inventory& operator=(const Inventory<T>& other)
    {
        Assign(other);
        return *this;
    }
};

#endif // INVENTORY_H

