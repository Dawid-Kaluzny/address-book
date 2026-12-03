#include <iostream>
#include <fstream>
#include <string>
#include <windows.h>
#include <vector>

using namespace std;

const string FILE_NAME = "AddressBook.txt";

struct Contact
{
    string firstName;
    string lastName;
    string phoneNumber;
    string mail;
    string address;
    int id;
};

int addNewContact(vector<Contact> &contacts, int lastContactID);
bool checkIfContactAlreadyExists(Contact contact, vector<Contact> &contacts);
void saveContactToFile(Contact contact);
int loadContactsFromFile(vector<Contact> &contacts);
int updateContactsInFile(vector<Contact> &contacts);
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
    int lastContactID = 0;
    char choice;

    lastContactID = loadContactsFromFile(contacts);

    while (true)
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
        cout << "9. Zakoncz program" << endl;

        cout << endl
             << "Twoj wybor: ";
        choice = enterCharacter();

        switch (choice)
        {
        case '1':
            lastContactID = addNewContact(contacts, lastContactID);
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
        case '9':
            exit(0);
        }
    }
}

int addNewContact(vector<Contact> &contacts, int lastContactID)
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
        saveContactToFile(newContact);
        cout << "Kontakt zostal dodany do Twojej ksiazki adresowej!" << endl;
    }
    system("pause");

    return lastContactID;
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

void saveContactToFile(Contact contact)
{
    fstream file;

    file.open(FILE_NAME, ios::out | ios::app);
    if (!file.good())
    {
        cout << "Problem z zapisem kontaktu do pliku!";
        Sleep(2000);
    }
    else
    {
        file << contact.id << "|";
        file << contact.firstName << "|";
        file << contact.lastName << "|";
        file << contact.phoneNumber << "|";
        file << contact.mail << "|";
        file << contact.address << "|" << endl;
    }
    file.close();
}

int loadContactsFromFile(vector<Contact> &contacts)
{
    Contact contact;
    int lastContactID = 0;
    fstream file;
    string textLine;
    int fieldIndex = 1;

    file.open(FILE_NAME, ios::in);
    if (!file.good())
    {
        cout << "Problem z otworzeniem pliku z kontaktami!";
        Sleep(2000);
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
                contact.firstName = textLine;
                break;
            case 3:
                contact.lastName = textLine;
                break;
            case 4:
                contact.phoneNumber = textLine;
                break;
            case 5:
                contact.mail = textLine;
                break;
            case 6:
                contact.address = textLine;
                break;
            }
            if (fieldIndex == 6)
            {
                if (contact.id != 0)
                {
                    lastContactID = contact.id;
                }
                contacts.push_back(contact);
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

int updateContactsInFile(vector<Contact> &contacts)
{
    fstream file;
    int lastContactID = 0;

    file.open(FILE_NAME, ios::out | ios::trunc);
    if (!file.good())
    {
        cout << "Problem z otwarciem pliku!";
        Sleep(2000);
    }
    else
    {
        for (Contact contact : contacts)
        {
            file << contact.id << "|";
            file << contact.firstName << "|";
            file << contact.lastName << "|";
            file << contact.phoneNumber << "|";
            file << contact.mail << "|";
            file << contact.address << "|" << endl;
            lastContactID = contact.id;
        }
    }
    file.close();
    return lastContactID;
}

int deleteContact(vector<Contact> &contacts, int lastContactID)
{
    int id;
    int itemToDelete;
    bool contactAlreadyExists = false;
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
            lastContactID = updateContactsInFile(contacts);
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
        updateContactsInFile(contacts);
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