#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <vector>

using namespace std;

const string CONTACTS_FILE_NAME = "AddressBook.txt";
const string USERS_FILE_NAME = "Users.txt";

struct Contact
{
    string firstName;
    string lastName;
    string phoneNumber;
    string mail;
    string address;
    int id;
};

struct User
{
    string login;
    string password;
    int userID;
};

void registerUser(vector<User> &users);
string encodePassword(string &password);
string decodePassword(string &encodedText);
int loginUser(vector<User> &users);
void changePassword(vector<User> &users, int loggedUserID);
int addNewContact(vector<Contact> &contacts, int lastContactID, int loggedUserID);
bool checkIfUserAlreadyExists(User user, vector<User> &users);
bool checkIfContactAlreadyExists(Contact contact, vector<Contact> &contacts);
void saveUserToFile(User user);
void loadUsersFromFile(vector<User> &users);
void updateUsersInFile(vector<User> &users);
void saveContactToFile(Contact contact, int loggedUserID);
int loadContactsFromFile(vector<Contact> &contacts, int loggedUserID);
int updateContactsInFile(vector<Contact> &contacts, Contact contactToChange, bool isContactToBeDeleted);
int deleteContact(vector<Contact> &contacts, int lastContactID);
void editContact(vector<Contact> &contacts);
void searchContactsByFirstName(vector<Contact> &contacts);
void searchContactsByLastName(vector<Contact> &contacts);
void viewAllContacts(vector<Contact> &contacts);
void viewContact(Contact contact);
string enterText();
int enterInteger();
char enterCharacter();
string enterPhoneNumber();
string enterMail();

int main()
{
    vector<Contact> contacts;
    vector<User> users;
    int lastContactID = 0;
    int loggedUserID = 0;
    char choice;

    loadUsersFromFile(users);

    while (true)
    {
        if (!loggedUserID)
        {
            system("cls");
            cout << ">>> MENU GLOWNE <<<" << endl
                 << endl;
            cout << "1. Rejestracja" << endl;
            cout << "2. Logowanie" << endl;
            cout << "9. Koniec programu" << endl;

            cout << endl
                 << "Twoj wybor: ";
            choice = enterCharacter();

            switch (choice)
            {
            case '1':
                registerUser(users);
                break;
            case '2':
                loggedUserID = loginUser(users);
                lastContactID = loadContactsFromFile(contacts, loggedUserID);
                break;
            case '9':
                exit(0);
            }
        }
        else
        {
            system("cls");
            cout << ">>> KSIAZKA ADRESOWA <<<" << endl
                 << endl;
            cout << "1. Dodaj kontakt" << endl;
            cout << "2. Wyszukaj po imieniu" << endl;
            cout << "3. Wyszukaj po nazwisku" << endl;
            cout << "4. Wyswietl wszystkie kontakty" << endl;
            cout << "5. Usun kontakt" << endl;
            cout << "6. Edytuj kontakt" << endl;
            cout << "-----------------" << endl;
            cout << "8. Zmien haslo" << endl;
            cout << "9. Wyloguj sie" << endl;

            cout << endl
                 << "Twoj wybor: ";
            choice = enterCharacter();

            switch (choice)
            {
            case '1':
                lastContactID = addNewContact(contacts, lastContactID, loggedUserID);
                break;
            case '2':
                searchContactsByFirstName(contacts);
                break;
            case '3':
                searchContactsByLastName(contacts);
                break;
            case '4':
                viewAllContacts(contacts);
                break;
            case '5':
                lastContactID = deleteContact(contacts, lastContactID);
                break;
            case '6':
                editContact(contacts);
                break;
            case '8':
                changePassword(users, loggedUserID);
                break;
            case '9':
                loggedUserID = 0;
                contacts.clear();
            }
        }
    }
}

void registerUser(vector<User> &users)
{
    User newUser;
    string password;
    bool userAlreadyExists;

    system("cls");
    cout << ">>> DODAWANIE UZYTKOWNIKA <<<" << endl
         << endl;
    cout << "Podaj login: ";
    newUser.login = enterText();

    userAlreadyExists = checkIfUserAlreadyExists(newUser, users);

    while (userAlreadyExists)
    {
        cout << "Taki uzytkownik juz istnieje. Wpisz inna nazwe uzytkownika: ";
        newUser.login = enterText();
        userAlreadyExists = checkIfUserAlreadyExists(newUser, users);
    }

    cout << "Podaj haslo: ";
    password = enterText();
    newUser.password = encodePassword(password);

    newUser.userID = users.size() + 1;

    users.push_back(newUser);
    saveUserToFile(newUser);

    cout << "Konto zalozone pomyslnie!" << endl;
    system("pause");
}

string encodePassword(string &password)
{
    string encodedPassword;
    size_t passwordLength = password.length();

    for (size_t i = 0; i < passwordLength; i++)
    {
        int lowNibble = password[i] % 16;
        int highNibble = password[i] / 16;

        encodedPassword.push_back(lowNibble + 'A');
        encodedPassword.push_back(highNibble + 'A');
    }
    return encodedPassword;
}

string decodePassword(string &encodedText)
{
    string decodedText;
    size_t encodedLength = encodedText.length();

    for (size_t i = 0; i + 1 < encodedLength; i += 2)
    {
        int lowNibble = encodedText[i] - 'A';
        int highNibble = encodedText[i + 1] - 'A';

        char decodedChar = lowNibble + highNibble * 16;
        decodedText.push_back(decodedChar);
    }
    return decodedText;
}

int loginUser(vector<User> &users)
{
    string login;
    string password;

    system("cls");
    cout << ">>> LOGOWANIE <<<" << endl
         << endl;
    cout << "Podaj login: ";
    login = enterText();

    for (User user : users)
    {
        if (user.login == login)
        {
            for (int i = 0; i < 3; i++)
            {
                cout << "Podaj haslo. Pozostalo " << 3 - i << " prob: ";
                password = enterText();
                if (decodePassword(user.password) == password)
                {
                    cout << "Zalogowales sie!" << endl;
                    Sleep(1500);
                    return user.userID;
                }
            }
            cout << "Podales 3 razy bledne haslo. Powrot do menu glownego!" << endl;
            Sleep(3000);
            return 0;
        }
    }
    cout << "Nie ma uzytkownika z takim loginem" << endl;
    Sleep(1500);
    return 0;
}

void changePassword(vector<User> &users, int loggedUserID)
{
    string newPassword;
    string repeatedPassword;

    system("cls");
    cout << ">>> ZMIANA HASLA <<<" << endl
         << endl;
    cout << "Podaj nowe haslo: ";
    newPassword = enterText();
    cout << "Powtorz nowe haslo: ";
    repeatedPassword = enterText();

    if (newPassword == repeatedPassword)
    {
        for (size_t i = 0; i < users.size(); i++)
        {
            if (users[i].userID == loggedUserID)
            {
                users[i].password = encodePassword(newPassword);
                updateUsersInFile(users);
                cout << "Haslo zostalo zmienione!" << endl;
                break;
            }
        }
    }
    else
    {
        cout << "Podales 2 rozne hasla. Haslo nie zostanie zmienione" << endl;
    }
    system("pause");
}

int addNewContact(vector<Contact> &contacts, int lastContactID, int loggedUserID)
{
    Contact newContact;
    bool contactAlreadyExists;

    system("cls");
    cout << ">>> DODAWANIE KONTAKTU <<<" << endl
         << endl;
    cout << "Podaj imie: ";
    newContact.firstName = enterText();
    cout << "Podaj nazwisko: ";
    newContact.lastName = enterText();
    cout << "Podaj numer telefonu: ";
    newContact.phoneNumber = enterPhoneNumber();
    cout << "Podaj adres e-mail: ";
    newContact.mail = enterMail();
    cout << "Podaj adres zamieszkania: ";
    newContact.address = enterText();

    contactAlreadyExists = checkIfContactAlreadyExists(newContact, contacts);

    if (contactAlreadyExists)
    {
        cout << "Taki kontakt juz istnieje w ksiazce adresowej. Nie zostal ponownie dodany!" << endl;
    }
    else
    {
        newContact.id = ++lastContactID;
        contacts.push_back(newContact);
        saveContactToFile(newContact, loggedUserID);
        cout << "Kontakt zostal dodany do Twojej ksiazki adresowej!" << endl;
    }
    system("pause");

    return lastContactID;
}

bool checkIfUserAlreadyExists(User user, vector<User> &users)
{
    bool userAlreadyExists = false;

    for (User client : users)
    {
        if (client.login == user.login)
        {
            userAlreadyExists = true;
            break;
        }
    }
    return userAlreadyExists;
}

bool checkIfContactAlreadyExists(Contact contact, vector<Contact> &contacts)
{
    bool contactAlreadyExists = false;

    for (Contact address : contacts)
    {
        if (address.firstName == contact.firstName && address.lastName == contact.lastName && address.phoneNumber == contact.phoneNumber && address.mail == contact.mail && address.address == contact.address)
        {
            contactAlreadyExists = true;
            break;
        }
    }
    return contactAlreadyExists;
}

void saveUserToFile(User user)
{
    fstream file;

    file.open(USERS_FILE_NAME, ios::out | ios::app);
    if (!file.good())
    {
        cout << "Problem z zapisem uzytkownika do pliku!";
        Sleep(2000);
    }
    else
    {
        file << user.userID << "|";
        file << user.login << "|";
        file << user.password << "|" << endl;
    }
    file.close();
}

void loadUsersFromFile(vector<User> &users)
{
    User user;
    fstream file;
    string textLine;
    int fieldIndex = 1;

    file.open(USERS_FILE_NAME, ios::in);
    if (!file.good())
    {
        cout << "Problem z otworzeniem pliku z uzytkownikami!";
    }
    else
    {
        while (getline(file, textLine, '|'))
        {
            switch (fieldIndex)
            {
            case 1:
                user.userID = atoi(textLine.c_str());
                break;
            case 2:
                user.login = textLine;
                break;
            case 3:
                user.password = textLine;
                break;
            }
            if (fieldIndex == 3)
            {
                users.push_back(user);
                fieldIndex = 1;
            }
            else
            {
                fieldIndex++;
            }
        }
    }
    file.close();
}

void updateUsersInFile(vector<User> &users)
{
    fstream file;

    file.open(USERS_FILE_NAME, ios::out | ios::trunc);
    if (!file.good())
    {
        cout << "Problem z otworzeniem pliku z uzytkownikami!";
        Sleep(2000);
    }
    else
    {
        for (User user : users)
        {
            file << user.userID << "|";
            file << user.login << "|";
            file << user.password << "|" << endl;
        }
    }
    file.close();
}

void saveContactToFile(Contact contact, int loggedUserID)
{
    fstream file;

    file.open(CONTACTS_FILE_NAME, ios::out | ios::app);
    if (!file.good())
    {
        cout << "Problem z zapisem kontaktu do pliku!";
        Sleep(2000);
    }
    else
    {
        file << contact.id << "|";
        file << loggedUserID << "|";
        file << contact.firstName << "|";
        file << contact.lastName << "|";
        file << contact.phoneNumber << "|";
        file << contact.mail << "|";
        file << contact.address << "|" << endl;
    }
    file.close();
}

int loadContactsFromFile(vector<Contact> &contacts, int loggedUserID)
{
    Contact contact;
    int lastContactID = 0;
    int userID;
    fstream file;
    string textLine;
    int fieldIndex = 1;

    file.open(CONTACTS_FILE_NAME, ios::in);
    if (!file.good())
    {
        cout << "Problem z otworzeniem pliku z kontaktami!";
    }
    else
    {
        while (getline(file, textLine, '|'))
        {
            switch (fieldIndex)
            {
            case 1:
                contact.id = atoi(textLine.c_str());
                break;
            case 2:
                userID = atoi(textLine.c_str());
                break;
            case 3:
                contact.firstName = textLine;
                break;
            case 4:
                contact.lastName = textLine;
                break;
            case 5:
                contact.phoneNumber = textLine;
                break;
            case 6:
                contact.mail = textLine;
                break;
            case 7:
                contact.address = textLine;
                break;
            }
            if (fieldIndex == 7)
            {
                if (contact.id != 0)
                {
                    lastContactID = contact.id;
                }
                if (userID == loggedUserID)
                {
                    contacts.push_back(contact);
                }
                fieldIndex = 1;
            }
            else
            {
                fieldIndex++;
            }
        }
    }
    file.close();

    return lastContactID;
}

int updateContactsInFile(vector<Contact> &contacts, Contact contactToChange, bool isContactToBeDeleted)
{
    fstream sourceFile;
    fstream targetFile;
    string tmpFileName = "Tmp_" + CONTACTS_FILE_NAME;
    Contact contact;
    int lastContactID = 0;
    int userID;
    string textLine;
    int fieldIndex = 1;

    sourceFile.open(CONTACTS_FILE_NAME, ios::in);
    targetFile.open(tmpFileName, ios::out | ios::trunc);
    if (!sourceFile.good() || !targetFile.good())
    {
        cout << "Problem z otworzeniem pliku z kontaktami!";
        Sleep(2000);
    }
    else
    {
        while (getline(sourceFile, textLine, '|'))
        {
            switch (fieldIndex)
            {
            case 1:
                contact.id = atoi(textLine.c_str());
                break;
            case 2:
                userID = atoi(textLine.c_str());
                break;
            case 3:
                contact.firstName = textLine;
                break;
            case 4:
                contact.lastName = textLine;
                break;
            case 5:
                contact.phoneNumber = textLine;
                break;
            case 6:
                contact.mail = textLine;
                break;
            case 7:
                contact.address = textLine;
                break;
            }
            if (fieldIndex == 7)
            {
                if (contact.id == contactToChange.id)
                {
                    if (isContactToBeDeleted)
                    {
                        fieldIndex = 1;
                        continue;
                    }
                    else
                    {
                        contact = contactToChange;
                    }
                }
                targetFile << contact.id << "|";
                targetFile << userID << "|";
                targetFile << contact.firstName << "|";
                targetFile << contact.lastName << "|";
                targetFile << contact.phoneNumber << "|";
                targetFile << contact.mail << "|";
                targetFile << contact.address << "|" << endl;
                lastContactID = contact.id;
                fieldIndex = 1;
            }
            else
            {
                fieldIndex++;
            }
        }
    }
    sourceFile.close();
    targetFile.close();
    remove(CONTACTS_FILE_NAME.c_str());
    rename(tmpFileName.c_str(), CONTACTS_FILE_NAME.c_str());

    return lastContactID;
}

int deleteContact(vector<Contact> &contacts, int lastContactID)
{
    int id;
    int itemToDelete;
    bool contactAlreadyExists = false;
    Contact contactToDelete;
    char choice;

    viewAllContacts(contacts);

    cout << "Podaj ID kontaktu ktory chcesz usunac: ";
    id = enterInteger();

    system("cls");
    cout << ">>> USUWANIE KONTAKTU <<<" << endl
         << endl;

    for (size_t i = 0; i < contacts.size(); i++)
    {
        if (contacts[i].id == id)
        {
            viewContact(contacts[i]);
            itemToDelete = i;
            contactToDelete = contacts[i];
            contactAlreadyExists = true;
        }
    }
    if (!contactAlreadyExists)
    {
        cout << "Nie ma kontaktu z takim ID!" << endl;
    }
    else
    {
        cout << "Czy na pewno chcesz usunac ten kontakt? (t/n): ";
        choice = enterCharacter();

        if (choice == 't' || choice == 'T')
        {
            contacts.erase(contacts.begin() + itemToDelete);
            lastContactID = updateContactsInFile(contacts, contactToDelete, true);
            cout << endl
                 << "Kontakt zostal usuniety z Twojej ksiazki adresowej" << endl;
        }
    }
    system("pause");
    return lastContactID;
}

void editContact(vector<Contact> &contacts)
{
    int id;
    int itemToEdit;
    bool contactFound = false;
    char choice;
    Contact newContact;
    bool duplicateContactExists;

    viewAllContacts(contacts);

    cout << "Podaj ID kontaktu ktory chcesz edytowac: ";
    id = enterInteger();

    system("cls");
    cout << ">>> EDYCJA KONTAKTU <<<" << endl
         << endl;

    for (size_t i = 0; i < contacts.size(); i++)
    {
        if (contacts[i].id == id)
        {
            viewContact(contacts[i]);
            itemToEdit = i;
            contactFound = true;
            newContact = contacts[i];
        }
    }
    if (!contactFound)
    {
        cout << "Nie ma kontaktu z takim ID!" << endl;
        system("pause");
        return;
    }

    cout << "Jaka informacje chcesz edytowac?" << endl;
    cout << "1. Imie" << endl;
    cout << "2. Nazwisko" << endl;
    cout << "3. Numer telefonu" << endl;
    cout << "4. E-mail" << endl;
    cout << "5. Adres" << endl;
    cout << "6. Powrot do menu" << endl;

    cout << endl
         << "Twoj wybor: ";
    choice = enterCharacter();

    switch (choice)
    {
    case '1':
    {
        cout << "Podaj imie: ";
        newContact.firstName = enterText();
        break;
    }
    case '2':
    {
        cout << "Podaj nazwisko: ";
        newContact.lastName = enterText();
        break;
    }
    case '3':
    {
        cout << "Podaj numer telefonu: ";
        newContact.phoneNumber = enterPhoneNumber();
        break;
    }
    case '4':
    {
        cout << "Podaj adres e-mail: ";
        newContact.mail = enterMail();
        break;
    }
    case '5':
    {
        cout << "Podaj adres zamieszkania: ";
        newContact.address = enterText();
        break;
    }
    case '6':
    {
        return;
    }
    default:
    {
        cout << "Nie podano zadnej prawidlowej opcji. Powrot do menu glownego" << endl;
        system("pause");
        return;
    }
    }

    duplicateContactExists = checkIfContactAlreadyExists(newContact, contacts);

    if (duplicateContactExists)
    {
        cout << "Taki kontakt juz istnieje w ksiazce adresowej. Kontakt nie zostanie zaktualizowany!" << endl;
    }
    else
    {
        contacts[itemToEdit] = newContact;
        updateContactsInFile(contacts, newContact, false);
        cout << "Kontakt zostal zaktualizowany!" << endl;
    }
    system("pause");
}

void searchContactsByFirstName(vector<Contact> &contacts)
{
    string firstName;
    bool contactAlreadyExists = false;

    cout << "Podaj imie: ";
    firstName = enterText();

    system("cls");
    cout << ">>> WYSZUKIWANIE PO IMIENIU: " << firstName << " <<<" << endl
         << endl;

    for (Contact contact : contacts)
    {
        if (contact.firstName == firstName)
        {
            viewContact(contact);
            contactAlreadyExists = true;
        }
    }
    if (!contactAlreadyExists)
    {
        cout << "Nie ma kontaktu z takim imieniem w Twojej ksiazce adresowej" << endl;
    }
    system("pause");
}

void searchContactsByLastName(vector<Contact> &contacts)
{
    string lastName;
    bool contactAlreadyExists = false;

    cout << "Podaj nazwisko: ";
    lastName = enterText();

    system("cls");
    cout << ">>> WYSZUKIWANIE PO NAZWISKU: " << lastName << " <<<" << endl
         << endl;

    for (Contact contact : contacts)
    {
        if (contact.lastName == lastName)
        {
            viewContact(contact);
            contactAlreadyExists = true;
        }
    }
    if (!contactAlreadyExists)
    {
        cout << "Nie ma kontaktu z takim nazwiskiem w Twojej ksiazce adresowej" << endl;
    }
    system("pause");
}

void viewAllContacts(vector<Contact> &contacts)
{
    system("cls");
    cout << ">>> WYSWIETL WSZYSTKIE KONTAKTY <<<" << endl
         << endl;

    for (Contact contact : contacts)
    {
        viewContact(contact);
    }
    if (contacts.size() == 0)
    {
        cout << "Nie masz jeszcze kontaktow w Twojej ksiazce adresowej" << endl;
    }
    system("pause");
}

void viewContact(Contact contact)
{
    cout << "ID: \t\t\t" << contact.id << endl;
    cout << "Imie: \t\t\t" << contact.firstName << endl;
    cout << "Nazwisko: \t\t" << contact.lastName << endl;
    cout << "Numer telefonu: \t" << contact.phoneNumber << endl;
    cout << "E-mail: \t\t" << contact.mail << endl;
    cout << "Adres: \t\t\t" << contact.address << endl
         << endl;
}

string enterText()
{
    string inputData;
    getline(cin, inputData);
    return inputData;
}

int enterInteger()
{
    string inputData;
    int number;
    bool isNumber = false;

    while (!isNumber)
    {
        getline(cin, inputData);
        isNumber = true;

        for (char sign : inputData)
        {
            if (!isdigit(sign))
            {
                isNumber = false;
            }
        }
        if (inputData.length() == 0)
        {
            isNumber = false;
        }

        if (!isNumber)
        {
            cout << "To nie jest liczba calkowita. Wpisz ponownie." << endl;
        }
    }
    number = stoi(inputData);
    return number;
}

char enterCharacter()
{
    string inputData;
    char sign;

    while (true)
    {
        getline(cin, inputData);

        if (inputData.length() == 1)
        {
            sign = inputData[0];
            break;
        }
        cout << "To nie jest pojedynczy znak. Wpisz ponownie." << endl;
    }
    return sign;
}

string enterPhoneNumber()
{
    string phoneNumber;
    phoneNumber = enterText();
    int textLength = phoneNumber.length();
    int i = 0;

    while (i < textLength)
    {
        if (!isdigit(phoneNumber[i]) && phoneNumber[i] != '+' && phoneNumber[i] != '-' && phoneNumber[i] != ' ')
        {
            cout << "Nieprawidlowy format telefonu! Wprowadz numer ponownie!" << endl;
            cout << "Podaj numer telefonu: ";
            phoneNumber = enterText();
            textLength = phoneNumber.length();
            i = 0;
        }
        else
        {
            i++;
        }
    }
    return phoneNumber;
}

string enterMail()
{
    string mail;
    mail = enterText();

    while (true)
    {
        size_t positionAtSign = mail.find('@');

        if (positionAtSign != string::npos && mail.find('.', positionAtSign) != string::npos)
        {
            break;
        }
        cout << "Nieprawidlowy format maila! Wprowadz e-mail ponownie!" << endl;
        cout << "Podaj adres e-mail: ";
        mail = enterText();
    }
    return mail;
}