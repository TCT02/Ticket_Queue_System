// Ticket_Queue_System.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>

using namespace std;

// TicketItem Class : Holds all the data that goes inside the Node
class TicketItem {
public:
    string personName;
    string reserveCode;

    TicketItem(string name, string code) { // constructor
        this->personName = name;
        this->reserveCode = code;
    }

    void print() {
        cout << personName << " "; //altered print for readability purposes
        cout << reserveCode << " " << endl;
    }

    ~TicketItem() { //destructor        
        personName = "";
        reserveCode = "";
    }
};


// Node Class : Node for the LinkedList
template <typename T> class Node {
public:
    T* data;
    Node<T>* nextNode;

    Node(T* value) { //Constructor
        this->data = value;
        nextNode = nullptr;
    }
    void print() {
        data->print();
    }

    ~Node() { //Destructor

        delete data;
        data = nullptr;
        nextNode = nullptr;
    }

};

//LinkedList Class : Container for Nodes
template <typename T> class LLStack {
private:
    Node<T>* top;
    int stackSize;
    const int SMAXITEMS = 8;

public:
    // Constructor
    LLStack(T* value) {
        Node<T>* newNode = new Node<T>(value);
        top = newNode;
        stackSize = 1;
    }

    // Blank Constructor
    LLStack() {
        top = nullptr;
        stackSize = 0;
    }

    // Destructor
    ~LLStack() {
        //cout << "LLStack object deleted by destructor" << endl;
        Node<T>* temp = top;
        while (top) {
            top = top->nextNode;
            delete temp;
            temp = top;
        }
    }

    void print() { //original print
        Node<T>* temp = top;
        while (temp != nullptr) {
            temp->print();
            temp = temp->nextNode;
            pop(); //remove if there are issues after testing

        }
    }

    int getStackSize() {
        return stackSize;
    }

    int getStackMax() {
        return SMAXITEMS;
    }

    //All insert methods
    //Insert at beginning

    void push(T* item) {
        Node<T>* newNode = new Node<T>(item);
        if (stackSize == 0) {
            top = newNode;
        }
        else {
            newNode->nextNode = top;
            top = newNode;
        }
        stackSize++;
    }

    //All delete Methods

    //Delete Head
    void pop() {
        if (stackSize == 0)
            return;
        Node<T>* temp = top;
        if (stackSize == 1) {
            top = nullptr;
        }
        else {
            top = top->nextNode;
        }
        delete temp;
        stackSize--;
    }

    //Delete at Index

    bool IsFull() {
        if (stackSize == SMAXITEMS) {
            return true;
        }
        else {
            return false;
        }
    }

    bool IsEmpty() {
        return (top == nullptr || stackSize == 0);
    }

    T* peek() {
        if (top != nullptr) {
            return top->data;
        }
        else {
            cout << "Null, nothing is queued" << endl;
            return nullptr;
        }
    }

    void moveFrom(LLStack<TicketItem>* source) { //move source tickets to reciever

        while (!source->IsEmpty()) {
            T* oldItem = source->peek();
            T* newItem = new T(oldItem->personName, oldItem->reserveCode);
            push(newItem); //push to recieving Stack
            source->pop();
        }
    }

    void copyFrom(LLStack<TicketItem>* original) { // move source tickets to reciever tickets. 
        LLStack<TicketItem>* saveEnqStack = new LLStack<TicketItem>();

        while (!original->IsEmpty()) {
            T* oldItem = original->peek();
            T* newItem = new T(oldItem->personName, oldItem->reserveCode);
            T* newItem2 = new T(oldItem->personName, oldItem->reserveCode);
            push(newItem); //push to recieving Stack
            saveEnqStack->push(newItem2); //preserve source stack
            original->pop();
        }

        original->moveFrom(saveEnqStack); //send preserved data back to original

    }


};//end of LLStack

template <typename T> class StackQ {
public:

    int queueSize;
    const int QMAXITEMS = 8;

    LLStack<TicketItem>* enQStack = new LLStack<TicketItem>();
    LLStack<TicketItem>* deQStack = new LLStack<TicketItem>();
    LLStack<TicketItem>* tempQStack = new LLStack<TicketItem>();
    LLStack<TicketItem>* tempQStack2 = new LLStack<TicketItem>();

    StackQ() { //constructor
        queueSize = 0;
    }

    ~StackQ() { // Destructor
        delete enQStack;
        delete deQStack;
        delete tempQStack;
        delete tempQStack2;
        cout << "    StackQ Destructor: running other Destructors" << endl;
        cout << "" << endl;
        cout << "   LLStack Destructor: Calling Node Destructor" << endl;
        cout << "" << endl;
        cout << "      Node Destructor: Nodes deleted" << endl;
        cout << "" << endl;
        cout << "TicketItem Destructor: Ticket objects deleted by Node Destructor" << endl;
        cout << "" << endl;
        cout << "                       LLStack objects deleted" << endl;
    }

    void print() { //prints both stacks and clears them out
        cout << "Enqueue Stack: " << enQStack->getStackSize() << endl;
        tempQStack->copyFrom(enQStack); //copy original to temp

        tempQStack2->moveFrom(tempQStack); //reverse copy
        tempQStack2->print(); //prints a copy enQStack which also empties tempQStack2 for reuse

        cout << "Dequeue Stack: " << deQStack->getStackSize() << endl;
        tempQStack->copyFrom(deQStack); //copy original to temp

        tempQStack2->moveFrom(tempQStack); //reverse copy
        tempQStack2->print(); //prints a copy deQStack which also empties tempQStack2 for reuse
    }


    void printQueue() { //prints the tickets in Queue order

        if (IsEmpty()) {
            cout << "Nothing in Queue" << endl;
            return;
        }

        if (deQStack->IsEmpty()) {
            tempQStack->copyFrom(enQStack); //copy original to temp

            cout << "Ticket Queue (From Top: First to Last)" << endl;
            tempQStack->print();
        }
        else {
            tempQStack->copyFrom(deQStack); //copy original deQStack to temp which makes it NOT queue order
            tempQStack2->moveFrom(tempQStack); // move tickets to another stack to reverse the tickets

            cout << "Ticket Queue (From Top: First to Last)" << endl;
            tempQStack2->print();
        }

    }


    void displayQSize() {
        if (IsEmpty()) { //originally (deQStack->IsEmpty() && enQStack->IsEmpty())
            cout << "Queue Size: 0" << endl;
            return;
        }
        if (!deQStack->IsEmpty()) {
            cout << "Queue Size: " << deQStack->getStackSize() << endl;
        }
        else {
            cout << "Queue Size: " << enQStack->getStackSize() << endl;
        }


    }

    bool IsFull() {
        if (queueSize == QMAXITEMS) {
            return true;
        }
        else {
            return false;
        }
    }

    bool IsEmpty() { //Check if Both stacks are empty
        if (enQStack->IsEmpty() && deQStack->IsEmpty()) {
            return true;
        }
        else {
            return false;
        }
    }

    void enqueue(T* item) {
        if (IsFull()) { //orignally (enQStack->getStackSize() == QMAXITEMS)
            system("cls");
            cout << "Queue is full. Cannot have more than " << enQStack->getStackMax() << " items" << endl;
            return;
        }
        else {
            system("cls");
            enQStack->push(item);
            queueSize = enQStack->getStackSize();
            cout << "Ticket added" << endl;
        }
    }

    void dequeue() {
        cout << "Starting dequeue operation..." << endl;

        if (deQStack->IsEmpty()) {
            cout << "deQStack is empty, transferring from enQStack..." << endl;
            deQStack->moveFrom(enQStack);
        }


        if (deQStack->IsEmpty()) {
            cout << "Nothing to dequeue. The queue is empty." << endl;
            return;
        }

        cout << "Popping from deQStack..." << endl;
        deQStack->pop();
        queueSize = deQStack->getStackSize();
    }

    T* peek() {

        cout << "Person at the head of the Queue:" << endl;
        if (deQStack->IsEmpty()) {

            tempQStack->moveFrom(enQStack); //testing function (Seems to work)
            return tempQStack->peek(); //peek top of temp which is now the first ticket in line (bottom of enQ stack)                             
        }

        if (!deQStack->IsEmpty()) {
            return deQStack->peek();
        }
        else {
            cout << "Queue is empty." << endl;
            return nullptr;
        }
    }

    void mainMenu() {
        string resp;
        TicketItem* t1 = new TicketItem("Mark", "1241236");
        TicketItem* t2 = new TicketItem("Jake", "6849213");

        enQStack->push(t1);
        enQStack->push(t2);

        cout << "There are 2 prepopulated tickets for testing" << endl;
        do {

            cout << endl;
            cout << "What would you like to do with the Ticket Queue?" << endl;
            cout << endl;
            cout << "   (A) Add Item to Ticket Queue " << endl;
            cout << "   (B) Delete from Ticket Queue " << endl;
            cout << "   (C) Peek from the Ticket Queue " << endl;
            cout << "   (D) Display the Ticket Queue " << endl;
            cout << "   (E) Display Ticket Queue Size " << endl;
            cout << "   (F) Display enQStack and deQStack " << endl;
            cout << "   (G) Exit " << endl;
            cout << endl;
            cout << "Type a corresponding letter to pick your option, then press enter" << endl;

            cout << "   Your Entry: "; getline(cin, resp); cout << endl;
            transitionText();

            switch (toupper(resp.at(0))) {
            case 'A': //Add ticket to queue           
                enqueue(getNewData());
                break;

            case 'B': //Delete Ticket from queue
                dequeue();
                break;

            case 'C': //Peek Queue
                if (T* item = peek()) {
                    item->print();
                }
                enQStack->moveFrom(tempQStack); //enQStack is restored
                break;

            case 'D': //Display Queued Tickets
                printQueue();
                break;

            case 'E': //Display Queue Size
                displayQSize();
                break;

            case 'F': //Display enQStack and deQStack
                print();
                break;

            default:
                if (resp == "g") {
                    break;
                }
                else {
                    cout << "Invalid Input, please choose an existing option" << endl;
                    transitionText();
                    break;
                }
            }

        } while (resp != "g");


    }

    void transitionText() { // Transition text for user to see //helper function
        cout << endl;
        cout << "   Press [Enter] to Proceed " << endl;
        string nextPage;
        getline(cin, nextPage);
        system("cls");
    } // end of transitionText(main menu transition)

    T* getNewData() { //Accepts user input for the creation of a new ticket entry
        string resp;
        TicketItem* dataIn = new TicketItem("name", "code");

        cout << "Type a name for your new entry, then press enter." << endl;
        getline(cin, resp);
        dataIn->personName = resp;
        cout << "Type a reserve code for your new entry, then press enter." << endl;
        getline(cin, resp);
        dataIn->reserveCode = resp;

        return dataIn;
    }

};//end of StackQ



//Main Program

int main() {

    //LLStack<TicketItem>::StackQ* queue = new LLStack<TicketItem>::StackQ();

    StackQ<TicketItem>* queue = new StackQ<TicketItem>;

    queue->mainMenu();
    delete queue;

    return 0;
};
