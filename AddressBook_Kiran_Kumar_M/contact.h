#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

int validate_name(AddressBook *addressbook, char name_t[]);
int validate_phone(AddressBook *addressbook, char phone_t[]);
int validate_email(AddressBook *addressbook, char email_t[]);
void createContact(AddressBook *addressBook);
void searchContact(AddressBook *addressBook, int searchChoice);
void edit_name(AddressBook *addressBook, int arr_name[], int count);
void edit_phone(AddressBook *addressBook, int arr_phone[], int count);
void edit_email(AddressBook *addressBook, int arr_email[], int count);
void editContact(AddressBook *addressBook, int editChoice);
void delete(AddressBook *addressBook, int arr[], int count);
void deleteContact(AddressBook *addressBook, int deleteChoice);
void listContacts(AddressBook *addressBook, int sortChoice);
void initialize(AddressBook *addressBook);
void saveAndExit(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);
#endif
