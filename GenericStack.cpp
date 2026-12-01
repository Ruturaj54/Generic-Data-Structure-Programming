
//********************************************************************************
//+++++++++++++++++++++++Generic Based Stack DataStructure++++++++++++++++++++++++++++
//================================================================================

#include<iostream>
#include<stdlib.h>
using namespace std;

template<class T>
struct node
{
    T data;
    struct node<T> *next;
};

template<class T>
class Stack
{
    private:
        struct node<T> * first;
        int Count;
    public:
        Stack();
        ~Stack();
        Stack(const Stack&) = delete;
        Stack& operator=(const Stack&) = delete;
        void Push(T No);
        T Pop();
        void Display();
        int CountNode();
};

template<class T>
Stack<T>::Stack()
{
    first = NULL;
    Count = 0;
}

template<class T>
Stack<T>::~Stack()
{
    while(first != NULL)
    {
        Pop();
    }
}

template<class T>
void Stack<T>::Push(T No)
{
    struct node<T>* newn = NULL;
    newn = new struct node<T> ;
    newn->data = No;
    newn->next = NULL;

    if(first == NULL)
    {
        first = newn;
    }
    else
    {
        newn->next = first;
        first = newn;
    }

    Count++;
}


template<class T>
T Stack<T>::Pop()
{
    T Val = T();
    struct node<T> * Temp = first;
    if(first == NULL)
    {
        cout<<"Stack is Empty..\n";
        return T();     // no sentinel works for every T, so an empty stack gives a default value
    }
    else
    {
        Val = first->data;
        first = first->next;
        delete(Temp);
        Count--;

    }
    return Val;
}


template<class T>
void Stack<T>::Display()
{
    struct node<T>* Temp = first;

    while(Temp != NULL)
    {
        cout<<"| "<<Temp->data<<" |\n";
        Temp = Temp->next;
    }cout<<"  NULL\n";
}

template<class T>
int Stack<T>::CountNode()
{
    return Count;
}

int main()
{
    Stack<int> sobj;
    int iRet = 0;
    sobj.Push(100);
    sobj.Push(200);
    sobj.Push(300);
    sobj.Push(400);
    sobj.Display();


    iRet = sobj.Pop();
    cout<<"Popped Elements is : "<<iRet<<"\n";

    iRet = sobj.Pop();
    cout<<"Popped Elements is : "<<iRet<<"\n";

    iRet = sobj.Pop();
    cout<<"Popped Elements is : "<<iRet<<"\n";

    sobj.Display();




    // Pop returns T, so a float stack keeps the fraction
    Stack<float> fobj;
    fobj.Push(10.5);
    fobj.Push(20.25);
    cout<<"Popped float is : "<<fobj.Pop()<<"\n";
    cout<<"Elements left : "<<fobj.CountNode()<<"\n";

    return 0;
}