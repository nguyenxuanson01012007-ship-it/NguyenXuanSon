#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Work
{
private:
    int id;
    string content;
    int hours;
    string createdDate;
    string status;

public:
    Work(int id, string content, int hours, string createdDate)
    {
        this->id = id;
        this->content = content;
        this->hours = hours;
        this->createdDate = createdDate;
        this->status = "Dang lam";
    }

    int getId()
    {
        return id;
    }

    string getStatus()
    {
        return status;
    }

    void setContent(string content)
    {
        this->content = content;
    }

    void setStatus(string status)
    {
        this->status = status;
    }

    void show()
    {
        cout << "ID: " << id << endl;
        cout << "Noi dung: " << content << endl;
        cout << "So gio: " << hours << endl;
        cout << "Ngay tao: " << createdDate << endl;
        cout << "Trang thai: " << status << endl;
    }
};

class WorkManager
{
private:
    vector<Work> list;
    int autoId;

public:
    WorkManager()
    {
        autoId = 1;
    }

    void showAll()
    {
        if (list.size() == 0)
        {
            cout << "Danh sach rong!\n";
            return;
        }

        for (int i = 0; i < list.size(); i++)
        {
            list[i].show();
        }
    }

    void addWork()
    {
        string content, date;
        int hours;

        cin.ignore();
        cout << "Nhap noi dung: ";
        getline(cin, content);

        cout << "Nhap so gio: ";
        cin >> hours;

        cin.ignore();
        cout << "Nhap ngay tao (dd/MM/yyyy): ";
        getline(cin, date);

        Work w(autoId, content, hours, date);
        list.push_back(w);
        autoId++;

        cout << "Them cong viec thanh cong!\n";
    }

    void updateContent()
    {
        int id;
        cout << "Nhap ID cong viec: ";
        cin >> id;

        for (int i = 0; i < list.size(); i++)
        {
            if (list[i].getId() == id)
            {
                cin.ignore();
                string newContent;
                cout << "Nhap noi dung moi: ";
                getline(cin, newContent);
                list[i].setContent(newContent);
                cout << "Cap nhat thanh cong!\n";
                return;
            }
        }
        cout << "Khong tim thay cong viec!\n";
    }

    void changeStatus()
    {
        int id;
        cout << "Nhap ID cong viec: ";
        cin >> id;

        for (int i = 0; i < list.size(); i++)
        {
            if (list[i].getId() == id)
            {
                if (list[i].getStatus() != "Dang lam")
                {
                    cout << "Chi doi trang thai khi Dang lam!\n";
                    return;
                }

                int choice;
                cout << "1. Hoan thanh\n";
                cout << "2. Khong hoan thanh\n";
                cout << "Chon: ";
                cin >> choice;

                if (choice == 1)
                    list[i].setStatus("Hoan thanh");
                else if (choice == 2)
                    list[i].setStatus("Khong hoan thanh");
                else
                    cout << "Lua chon khong hop le!\n";

                return;
            }
        }
        cout << "Khong tim thay cong viec!\n";
    }

    void filterByStatus()
    {
        int choice;
        cout << "1. Dang lam\n";
        cout << "2. Hoan thanh\n";
        cout << "3. Khong hoan thanh\n";
        cout << "Chon: ";
        cin >> choice;

        string status;
        if (choice == 1)
            status = "Dang lam";
        else if (choice == 2)
            status = "Hoan thanh";
        else if (choice == 3)
            status = "Khong hoan thanh";
        else
        {
            cout << "Lua chon sai!\n";
            return;
        }

        bool found = false;
        for (int i = 0; i < list.size(); i++)
        {
            if (list[i].getStatus() == status)
            {
                list[i].show();
                found = true;
            }
        }

        if (!found)
            cout << "Khong co cong viec nao!\n";
    }
};

int main()
{
    WorkManager manager;
    int choice;

    do
    {
        cout << "\n-------- MENU --------\n";
        cout << "1. Hien thi danh sach\n";
        cout << "2. Them cong viec\n";
        cout << "3. Cap nhat noi dung CV\n";
        cout << "4. Chuyen trang thai\n";
        cout << "5. Loc cong viec theo trang thai\n";
        cout << "6. Thoat\n";
        cout << "Hay chon chuc nang: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            manager.showAll();
            break;
        case 2:
            manager.addWork();
            break;
        case 3:
            manager.updateContent();
            break;
        case 4:
            manager.changeStatus();
            break;
        case 5:
            manager.filterByStatus();
            break;
        case 6:
            cout << "Thoat chuong trinh!\n";
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 6);

    return 0;
}
