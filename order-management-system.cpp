#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

// base class
class Record
{
private:
    int orderID;
    int customerID;

public:
    void setOrderID(int id)
    {
        orderID = id;
    }

    void setCustomerID(int id)
    {
        customerID = id;
    }

    int getOrderID() const
    {
        return orderID;
    }

    int getCustomerID() const
    {
        return customerID;
    }

    void displayBasic() const
    {
        cout << orderID << "\t" << customerID << "\t";
    }
};

// derived class
// Order is a Record
class Order : public Record
{
private:
    string orderDate;
    int productCode;
    int count;
    float totalPrice;
    string address;

public:
    void setOrder()
    {
        int oID, cID;

        cout << "Order ID: ";
        cin >> oID;
        setOrderID(oID);

        cout << "Customer ID: ";
        cin >> cID;
        setCustomerID(cID);

        cout << "Order Date: ";
        cin >> orderDate;

        cout << "Product Code: ";
        cin >> productCode;

        cout << "Count of product: ";
        cin >> count;

        cout << "Total Price: ";
        cin >> totalPrice;

        cout << "Customer address: ";
        cin >> address;
    }

    void display() const
    {
        cout << getOrderID() << "\t"
             << getCustomerID() << "\t"
             << orderDate << "\t"
             << productCode << "\t"
             << count << "\t"
             << totalPrice << "\t"
             << address << endl;
    }

    void edit()
    {
        cout << "New Order Date: ";
        cin >> orderDate;

        cout << "New Product Code: ";
        cin >> productCode;

        cout << "New Count: ";
        cin >> count;

        cout << "New Total Price: ";
        cin >> totalPrice;

        cout << "New Address: ";
        cin >> address;
    }
};

// array of objects
Order orders[MAX];
int sizeArr = 0;

int findOrder(int id);
void listOrders();

int main()
{
    int choice;

    cout << "Welcome to the Order Management System\n";

    do
    {
        cout << "\n--- MAIN MENU ---\n";
        cout << "1. New Order\n";
        cout << "2. Find Order\n";
        cout << "3. List Orders\n";
        cout << "0. Exit\n";

        cout << "Choice (0-3): ";
        cin >> choice;

        if (choice == 1)
        {
            if (sizeArr < MAX)
            {
                orders[sizeArr].setOrder();
                sizeArr++;
                cout << "Order saved.\n";
            }
            else
            {
                cout << "Table full.\n";
            }
        }

        else if (choice == 2)
        {
            int id;
            cout << "Enter Order ID: ";
            cin >> id;

            int index = findOrder(id);

            if (index == -1)
            {
                cout << "Order not found.\n";
            }
            else
            {
                cout << "Order Found:\n";
                cout << "OrderID\tCustomerID\tDate\tProduct\tCount\tPrice\tAddress\n";

                orders[index].display();

                int sub;
                cout << "\n1. Edit\n2. Delete\n0. Exit this menu\nChoice (0-2): ";
                cin >> sub;

                if (sub == 1)
                {
                    orders[index].edit();
                    cout << "Order updated.\n";
                }

                else if (sub == 2)
                {
                    for (int i = index; i < sizeArr - 1; i++)
                    {
                        orders[i] = orders[i + 1];
                    }

                    sizeArr--;
                    cout << "Order deleted.\n";
                }
            }
        }

        else if (choice == 3)
        {
            listOrders();
        }

    } while (choice != 0);

    cout << "Goodbye!\n";
    return 0;
}

// find function (linear search)
int findOrder(int id)
{
    for (int i = 0; i < sizeArr; i++)
    {
        if (orders[i].getOrderID() == id)
            return i;
    }

    return -1;
}

// list function
void listOrders()
{
    if (sizeArr == 0)
    {
        cout << "No orders.\n";
        return;
    }

    cout << "OrderID\tCustomerID\tDate\tProduct\tCount\tPrice\tAddress\n";

    for (int i = 0; i < sizeArr; i++)
    {
        orders[i].display();
    }
}