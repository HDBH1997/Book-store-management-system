 /* ADDIS ABABA UNIVERSITY
        COLLEGE OF NATURAL AND COMPUTATIONAL SCIENCE
          SCHOOL OF INFORMATION SCIENCE
    COMPUTER PROGRAMMING PROJECT : BOOKSTORE MANAGEMENT SYSTEM
    GROUP : 8
    Group members                     ID number
     1.Fikrte Gebretsadkan            UGR/0451/17
     2.Hailetsion Debash              UGR/8486/17
     3.Hayder Yishak                  UGR/8455/17
     4.Ilili Fikadu                   UGR/9095/17
     5.Matewos Haile                  UGR/3575/17   
	                                                   Submitted to: Mr.Bantamlak 
	                                                   Submission date: 16/09/2017 
This C++ program is a BOOK STORE MANAGEMENT SYSTEM designed for registering and managing information about storekeeper,
books,and publishers.It supports two languages(English and Afaan Oromoo) and provides a text based menu interface for the 
user to perform operations such as registering,displaying,updating,searching and deleting books and publishers.Input validations
are included,especially for phone numbers and ISBN.The system stores data using fixed size arrays and uses simple string 
matching for search and update operations.It runs continuously until the user chooses to exit.*/

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

const int MAX_BOOKS = 100;
const int MAX_PUBLISHERS = 50;

struct StoreKeeper {
    string name;
    string id;
    string phone;
};

struct Book {
    string title;
    string author;
    string isbn;
    double price;
};

struct Publisher {
    string name;
    string address;
    string phone;
};

StoreKeeper storeKeeper;
bool storeKeeperRegistered = false;
Book books[MAX_BOOKS];
Publisher publishers[MAX_PUBLISHERS];
int numBooks = 0;
int numPublishers = 0;

bool isDigitsOnly(const string& str) {
    for (size_t i = 0; i < str.length(); i++) {
        if (!isdigit(str[i])) return false;
    }
    return true;
}

bool isValidPhoneNumber(const string& phone) {
    return (phone.length() == 10 && phone.substr(0, 2) == "09" && isDigitsOnly(phone));
}

int chooseLanguage() {
    int choice;
    cout << "Choose Language:\n1. English\n2. Afaan Oromoo\nEnter your choice (1 or 2): ";
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid choice. Please enter 1 or 2: ";
    }
    cin.ignore();
    return choice;
}

void displayMessage(int language, const string& English, const string& AfaanOromoo) {
    cout << (language == 1 ? English : AfaanOromoo) << endl;
}

void registerStoreKeeper(int language) {
    if (storeKeeperRegistered) {
        displayMessage(language, 
            "Store Keeper already registered.\n1. Update\n2. Exit\nEnter choice: ",
            "Tikseen Suuqaa duraanii galmaa'eera.\n1. Fooyyessi\n2. Bahi\nFilannoo galchi: ");
        
        int choice;
        while (!(cin >> choice) || (choice != 1 && choice != 2)) {
            cin.clear();
            cin.ignore(1000, '\n');
            displayMessage(language, "Invalid choice. Enter 1 or 2: ", "Filannoo sirrii miti. 1 ykn 2 galchi: ");
        }
        cin.ignore();
        
        if (choice == 1) {
            displayMessage(language, "Enter new Store Keeper Name: ", "Maqaa Tiksee Suuqaa Haaraa Galchi: ");
            getline(cin, storeKeeper.name);
            
            displayMessage(language, "Enter new Store Keeper ID: ", "LE Tiksee Suuqaa Haaraa Galchi: ");
            getline(cin, storeKeeper.id);
            
            string phone;
            do {
                displayMessage(language, "Enter new Store Keeper Phone (must start with 09 and be 10 digits): ", 
                                     "Bilbila Tiksee Suuqaa Haaraa Galchi (09 irraa jalqabee lakkoofsa 10 qabaachuu qaba): ");
                getline(cin, phone);
                if (!isValidPhoneNumber(phone)) {
                    displayMessage(language, "Invalid phone number!", "Bilbilni sirrii miti!");
                }
            } while (!isValidPhoneNumber(phone));
            storeKeeper.phone = phone;
            
            displayMessage(language, "Store Keeper Updated!", "Tikseen Suuqaa Fooyya'e!");
        }
        return;
    }

    displayMessage(language, "Enter Store Keeper Name: ", "Maqaa Tiksee Suuqaa Galchi: ");
    getline(cin, storeKeeper.name);
    
    displayMessage(language, "Enter Store Keeper ID: ", "LE Tiksee Suuqaa Galchi: ");
    getline(cin, storeKeeper.id);
    
    string phone;
    do {
        displayMessage(language, "Enter Store Keeper Phone (must start with 09 and be 10 digits): ", 
                             "Bilbila Tiksee Suuqaa Galchi (09 irraa jalqabee lakkoofsa 10 qabaachuu qaba): ");
        getline(cin, phone);
        if (!isValidPhoneNumber(phone)) {
            displayMessage(language, "Invalid phone number!", "Bilbilni sirrii miti!");
        }
    } while (!isValidPhoneNumber(phone));
    storeKeeper.phone = phone;
    
    storeKeeperRegistered = true;
    displayMessage(language, "Store Keeper Registered!", "Tikseen Suuqaa Galmaa'e!");
}

void registerBook(int language) {
    if (numBooks >= MAX_BOOKS) {
        displayMessage(language, "Maximum books limit reached.", "Kitaabni gahaa dhiheessee jira.");
        return;
    }

    Book b;
    displayMessage(language, "Enter Book Title: ", "Mata Duree Kitaabaa Galchi: ");
    getline(cin, b.title);
    
    displayMessage(language, "Enter Book Author: ", "Qalamee Kitaabaa Galchi: ");
    getline(cin, b.author);
    
    string isbn;
    do {
        displayMessage(language, "Enter Book ISBN (digits only): ", "LKSA Kitaabaa Galchi (raqqama qofa): ");
        getline(cin, isbn);
        if (!isDigitsOnly(isbn)) {
            displayMessage(language, "Invalid ISBN! Only digits allowed.", "LKSA sirrii miti! Raqqama qofa.");
        }
    } while (!isDigitsOnly(isbn));
    b.isbn = isbn;
    
    displayMessage(language, "Enter Book Price: ", "Gatii Kitaabaa Galchi: ");
    while (!(cin >> b.price)) {
        cin.clear();
        cin.ignore(1000, '\n');
        displayMessage(language, "Invalid price! Enter numbers only.", "Gatii sirrii miti! Lakkoofsa qofa galchi.");
    }
    cin.ignore();
    
    books[numBooks++] = b;
    displayMessage(language, "Book Registered!", "Kitaabni Galmaa'e!");
}

void registerPublisher(int language) {
    if (numPublishers >= MAX_PUBLISHERS) {
        displayMessage(language, "Maximum publishers limit reached.", "Maxxansaan gahaa dhiheessee jira.");
        return;
    }

    Publisher p;
    displayMessage(language, "Enter Publisher Name: ", "Maqaa Maxxansaa Galchi: ");
    getline(cin, p.name);
    
    displayMessage(language, "Enter Publisher Address: ", "Teessoo Maxxansaa Galchi: ");
    getline(cin, p.address);
    
    string phone;
    do {
        displayMessage(language, "Enter Publisher Phone (must start with 09 and be 10 digits): ", 
                             "Bilbila Maxxansaa Galchi (09 irraa jalqabee lakkoofsa 10 qabaachuu qaba): ");
        getline(cin, phone);
        if (!isValidPhoneNumber(phone)) {
            displayMessage(language, "Invalid phone number!", "Bilbilni sirrii miti!");
        }
    } while (!isValidPhoneNumber(phone));
    p.phone = phone;
    
    publishers[numPublishers++] = p;
    displayMessage(language, "Publisher Registered!", "Maxxansaan Galmaa'e!");
}

int findBook(const string& title) {
    for (int i = 0; i < numBooks; ++i) {
        if (books[i].title == title) return i;
    }
    return -1;
}

void displayBooks(int language) {
    if (numBooks == 0) {
        displayMessage(language, "No books registered yet.", "Hanga ammaatti kitaabni hin galmoofne.");
        return;
    }
    displayMessage(language, "List of Books:", "Tarreeffama Kitaabotaa:");
    for (int i = 0; i < numBooks; ++i) {
        cout << "Book #" << i + 1 << "\n  Title: " << books[i].title
             << "\n  Author: " << books[i].author
             << "\n  ISBN: " << books[i].isbn
             << "\n  Price: " << books[i].price <<" birr"<< endl;
    }
}

void searchBook(int language) {
    string title;
    displayMessage(language, "Enter Book Title to search: ", "Mata duree kitaabaa barbaaduuf galchi: ");
    getline(cin, title);
    int idx = findBook(title);
    if (idx != -1) {
        cout << "Found Book:\nTitle: " << books[idx].title << "\nAuthor: " << books[idx].author 
             << "\nISBN: " << books[idx].isbn << "\nPrice: " << books[idx].price << endl;
    } else {
        displayMessage(language, "Book not found.", "Kitaabni hin argamne.");
    }
}

void updateBook(int language) {
    string title;
    displayMessage(language, "Enter Book Title to update: ", "Mata duree kitaabaa fooyyessuuf galchi: ");
    getline(cin, title);
    int idx = findBook(title);
    if (idx != -1) {
        displayMessage(language, "Enter new Title: ", "Mata duree haaraa galchi: ");
        getline(cin, books[idx].title);
        
        displayMessage(language, "Enter new Author: ", "Qalamee haaraa galchi: ");
        getline(cin, books[idx].author);
        
        string isbn;
        do {
            displayMessage(language, "Enter new ISBN (digits only): ", "LKSA haaraa galchi (raqqama qofa): ");
            getline(cin, isbn);
            if (!isDigitsOnly(isbn)) {
                displayMessage(language, "Invalid ISBN! Only digits allowed.", "LKSA sirrii miti! Raqqama qofa.");
            }
        } while (!isDigitsOnly(isbn));
        books[idx].isbn = isbn;
        
        displayMessage(language, "Enter new Price: ", "Gatii haaraa galchi: ");
        while (!(cin >> books[idx].price)) {
            cin.clear();
            cin.ignore(1000, '\n');
            displayMessage(language, "Invalid price! Enter numbers only.", "Gatii sirrii miti! Lakkoofsa qofa galchi.");
        }
        cin.ignore();
        
        displayMessage(language, "Book updated successfully!", "Kitaabni milkaa'inaan fooyya'e!");
    } else {
        displayMessage(language, "Book not found.", "Kitaabni hin argamne.");
    }
}

void deleteBook(int language) {
    string title;
    displayMessage(language, "Enter Book Title to delete: ", "Mata duree kitaabaa balleessuuf galchi: ");
    getline(cin, title);
    int idx = findBook(title);
    if (idx != -1) {
        for (int i = idx; i < numBooks - 1; ++i) {
            books[i] = books[i + 1];
        }
        numBooks--;
        displayMessage(language, "Book deleted successfully!", "Kitaabni milkaa'inaan balleeffame!");
    } else {
        displayMessage(language, "Book not found.", "Kitaabni hin argamne.");
    }
}

int findPublisher(const string& name) {
    for (int i = 0; i < numPublishers; ++i) {
        if (publishers[i].name == name) return i;
    }
    return -1;
}

void displayPublishers(int language) {
    if (numPublishers == 0) {
        displayMessage(language, "No publishers registered yet.", "Hanga ammaatti maxxansaan hin galmoofne.");
        return;
    }
    displayMessage(language, "List of Publishers:", "Tarreeffama  Maxxansitootaa:");
    for (int i = 0; i < numPublishers; ++i) {
        cout << "Publisher #" << i + 1 << "\n  Name: " << publishers[i].name
             << "\n  Address: " << publishers[i].address
             << "\n  Phone: " << publishers[i].phone << endl;
    }
}

void searchPublisher(int language) {
    string name;
    displayMessage(language, "Enter Publisher Name to search: ", "Maqaa Maxxansaa barbaaduuf galchi: ");
    getline(cin, name);
    int idx = findPublisher(name);
    if (idx != -1) {
        cout << "Found Publisher:\nName: " << publishers[idx].name
             << "\nAddress: " << publishers[idx].address
             << "\nPhone: " << publishers[idx].phone << endl;
    } else {
        displayMessage(language, "Publisher not found.", "Maxxansaan hin argamne.");
    }
}

void updatePublisher(int language) {
    string name;
    displayMessage(language, "Enter Publisher Name to update: ", "Maqaa Maxxansaa fooyyessuuf galchi: ");
    getline(cin, name);
    int idx = findPublisher(name);
    if (idx != -1) {
        displayMessage(language, "Enter new Name: ", "Maqaa haaraa galchi: ");
        getline(cin, publishers[idx].name);

        displayMessage(language, "Enter new Address: ", "Teessoo haaraa galchi: ");
        getline(cin, publishers[idx].address);

        string phone;
        do {
            displayMessage(language, "Enter new Phone (must start with 09 and be 10 digits): ",
                                     "Bilbila haaraa galchi (09 irraa jalqabee lakkoofsa 10 qabaachuu qaba): ");
            getline(cin, phone);
            if (!isValidPhoneNumber(phone)) {
                displayMessage(language, "Invalid phone number!", "Bilbilni sirrii miti!");
            }
        } while (!isValidPhoneNumber(phone));
        publishers[idx].phone = phone;

        displayMessage(language, "Publisher updated successfully!", "Maxxansaan milkaa'inaan fooyya'e!");
    } else {
        displayMessage(language, "Publisher not found.", "Maxxansaan hin argamne.");
    }
}






void deletePublisher(int language) {
    string name;
    displayMessage(language, "Enter Publisher Name to delete: ", "Maqaa Maxxansaa balleessuuf galchi: ");
    getline(cin, name);
    int idx = findPublisher(name);
    if (idx != -1) {
        for (int i = idx; i < numPublishers - 1; ++i) {
            publishers[i] = publishers[i + 1];
        }
        numPublishers--;
        displayMessage(language, "Publisher deleted successfully!", "Maxxansaan milkaa'inaan balleeffame!");
    } else {
        displayMessage(language, "Publisher not found.", "Maxxansaan hin argamne.");
    }
}

void displayMenu(int language) {
    if (language == 1) {
        cout << "\nBookstore Management System\n"
             << "1. Register Store Keeper\n"
             << "2. Register Book\n"
             << "3. Register Publisher\n"
             << "4. Display Books\n"
             << "5. Display Publishers\n"
             << "6. Search Book\n"
             << "7. Update Book\n"
             << "8. Delete Book\n"
             << "9. Search Publisher\n"
             << "10. Update Publisher\n"
             << "11. Delete Publisher\n"
             << "0. Exit\n"
             << "Enter your choice: ";
    } else {
        cout << "\nSirna Bulchiinsa Mana Kitaabaa\n"
             << "1. Tiksee Suuqaa Galmeessi\n"
             << "2. Kitaaba Galmeessi\n"
             << "3. Maxxansaa Galmeessi\n"
             << "4. Kitaabota Mul'isi\n"
             << "5. Maxxansitoota Mul'isi\n"
             << "6. Kitaaba Barbaadi\n"
             << "7. Kitaaba Fooyyessi\n"
             << "8. Kitaaba Balleessi\n"
             << "9. Maxxansaa Barbaadi\n"
             << "10. Maxxansaa Fooyyessi\n"
             << "11. Maxxansaa Balleessi\n"
             << "0. Bahi\n"
             << "Filannoo kee galchi: ";
    }
}

int main() {
    int language = chooseLanguage();
    int choice;
    do {
        displayMenu(language);
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            displayMessage(language, "Invalid choice. Please try again.", "Filannoon kee sirrii miti. Irra deebi'i yaali.");
            displayMenu(language);
        }
        cin.ignore();
        
        switch (choice) {
            case 1: registerStoreKeeper(language); break;
            case 2: registerBook(language); break;
            case 3: registerPublisher(language); break;
            case 4: displayBooks(language); break;
            case 5: displayPublishers(language); break;
            case 6: searchBook(language); break;
            case 7: updateBook(language); break;
            case 8: deleteBook(language); break;
            case 9: searchPublisher(language); break;
            case 10: updatePublisher(language); break;
            case 11: deletePublisher(language); break;
            case 0: displayMessage(language, "Exiting...", "Bahaa..."); break;
            default: displayMessage(language, "Invalid choice. Please try again.", "Filannoon kee sirrii miti. Irra deebi'i yaali.");
        }

      
        }
    while (choice != 0);
    
    return 0;
}
