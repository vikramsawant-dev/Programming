#include<iostream>
using namespace std;

#pragma pack(1)
struct node
{
    int data;
    struct node *next;
    struct node *prev;   //$
};

typedef struct node NODE;
typedef struct node* PNODE;

class DoublyLL
{
    private:
        PNODE first;
        int iCount;

    public:
        DoublyLL();
        void Display();
        int Count();
        void InsertFirst(int iNo);
        void InsertLast(int iNo);
        void InsertAtPos(int iNo, int iPos);
        void DeleteFirst();
        void DeleteLast();
        void DeleteAtPos(int iPos);
};
DoublyLL::DoublyLL()
{
    cout<<"Inside constructor\n";
    this ->first = NULL;
    this ->iCount = 0;
}
void DoublyLL :: Display()
{
    PNODE temp = NULL;
    temp = this->first;

    cout<<"\nNULL<=>";

    while(temp != NULL)
    {
        cout<<"| "<<temp->data<<"| <=> ";
        temp = temp ->next;
    }
    cout<<"NULL\n";
}

int DoublyLL :: Count()
{
    return this->iCount;
}
void DoublyLL :: InsertFirst(int iNo)
{
    PNODE newn = NULL;

    newn = new NODE;

    newn ->data = iNo;
    newn ->next = NULL;
    newn ->prev = NULL;

    if(this ->first == NULL)
    {
        this ->first = newn;
    }
    else
    {
        newn ->next = this ->first;
        this->first ->prev = newn;
        this ->first = newn;
    }

    this ->iCount++;
}

void DoublyLL :: InsertLast(int iNo)
{
    PNODE newn = NULL;
    PNODE temp = NULL;

    newn = new NODE;

    newn ->data = iNo;
    newn ->next = NULL;
    newn ->prev = NULL;

    if(this ->first == NULL)
    {
        this ->first = newn;
    }
    else
    {
        temp = this ->first;

        while(temp ->next != NULL)
        {
            temp =temp ->next;
        }
        temp->next = newn;
        newn ->prev = temp;

    }

    this ->iCount++;
}

void DoublyLL :: InsertAtPos(int iNo, int iPos)
{
    PNODE temp = NULL;
    PNODE newn = NULL;
    int i = 0;

    if((iPos < 1) || (iPos > iCount+1))
    {
        cout<<"Invalid position\n";
        return;
    }

    if(iPos == 1)
    {
        this->InsertFirst(iNo);
    }
    else if(iPos == iCount+1)
    {
        this->InsertLast(iNo);
    }
    else
    {
        newn = new NODE;

        newn ->data = iNo;
        newn ->next = NULL;
        newn ->prev = NULL;   //$

        temp = this ->first;

        for(i = 1; i < iPos - 1; i++)
        {
            temp = temp ->next;
        }
        newn ->next = temp ->next;
        newn ->prev = temp;         //$
        temp ->next ->prev = newn;  //$
        temp ->next = newn;
    }
    this ->iCount++;
}

void DoublyLL :: DeleteFirst()
{
    if(NULL == this ->first)
    {
        return;
    }
    else if(this ->first ->next == NULL)
    {
        delete this ->first;
        this ->first = NULL;
    }
    else
    {
        PNODE temp = NULL;

        temp = this ->first;
        this ->first = temp ->next;
        this ->first ->prev = NULL;
        delete temp;
    }
    this ->iCount--;
}

void DoublyLL :: DeleteLast()
{
    PNODE temp = NULL;

    if(NULL == this ->first)
    {
        return;
    }
    else if(this ->first ->next == NULL)
    {
        delete this ->first;
        this ->first = NULL;
    }
    else
    {

        temp = this ->first;

        while(temp ->next ->next != NULL)
        {
            temp = temp ->next;
        }
        delete temp ->next;
        temp ->next = NULL;
    }
    this ->iCount--;
}

void DoublyLL :: DeleteAtPos(int iPos)
{
    PNODE temp = NULL;
    int i = 0;

    if((iPos < 1) || (iPos > iCount+1))
    {
        cout<<"Invalid position\n";
        return;
    }

    if(iPos == 1)
    {
        this->DeleteFirst();
    }
    else if(iPos == iCount+1)
    {
        this->DeleteLast();
    }
    else
    {
        temp = this ->first;

        for(i = 1; i < iPos - 1; i++)
        {
            temp = temp ->next;
        }
        temp ->next = temp ->next ->next;
        delete temp ->next ->prev;        //$
        temp ->next ->prev = temp;        //$
    }
    this ->iCount--;

}

int main()
{
   DoublyLL sobj;
   int iRet = 0;

   sobj.InsertFirst(51);
   sobj.InsertFirst(21);
   sobj.InsertFirst(11);

   sobj.Display();

   iRet = sobj.Count();

   cout<<"Number of elements are :"<<iRet<<endl;

   sobj.InsertLast(101);
   sobj.InsertLast(11);
   sobj.InsertLast(121);

   sobj.Display();

   iRet = sobj.Count();

   cout<<"Number of elements are :"<<iRet<<endl;

   sobj.DeleteFirst();

    sobj.Display();

    iRet = sobj.Count();

    cout<<"Number of elements are :"<<iRet<<endl;

    sobj.DeleteLast();

    sobj.Display();

    iRet = sobj.Count();

    cout<<"Number of elements are :"<<iRet<<endl;

    sobj.InsertAtPos(105,4);

    sobj.Display();

    iRet = sobj.Count();

    cout<<"Number of elements are :"<<iRet<<endl;

    sobj.DeleteAtPos(4);

    sobj.Display();

    iRet = sobj.Count();

    cout<<"Number of elements are :"<<iRet<<endl;


    return 0;
}