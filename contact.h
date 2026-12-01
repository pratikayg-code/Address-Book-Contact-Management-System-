#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {
    char name[50];
    char phone[20];
    char email[50];
} Contact;

typedef struct {
    Contact contacts[100];
    int contactCount;
} AddressBook;

void createContact(AddressBook *addressBook);
int validateName(char name[]);
int validatePhone(char phone[], AddressBook *addressBook);
int validateEmail(char email[], AddressBook *addressBook);
int Search_name(AddressBook *addressBook);
int Search_phone(AddressBook *addressBook);
int Search_email(AddressBook *addressBook);
void searchContact(AddressBook *addressBook,int  searchchoice);
void editContact(AddressBook *addressBook, int editchoice);
void deleteContact(AddressBook *addressBook, int deleteChoice);
void listContacts(AddressBook *addressBook,int sortCriteria);
void initialize(AddressBook *addressBook);
void saveContactsToFile(AddressBook *AddressBook);

#endif
