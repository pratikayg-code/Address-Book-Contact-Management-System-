#include <stdio.h>
#include "contact.h"
#include "file.h"

int main() 
{
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book
    loadContactsFromFile(&addressBook);

   do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save and Exit\n");		
        // printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) 
        {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                int searchChoice;
                printf("Select searching criteria:\n");
                printf("1. Search by name\n");
                printf("2. Search by phone\n");
                printf("3. Search by email\n");

                printf("Enter your choice: ");
                scanf("%d",&searchChoice);

                searchContact(&addressBook,searchChoice);
                break;
            case 3:
                int editChoice;
                printf("Select the edit criteria:\n");
                printf("1. Edit by name\n");
                printf("2. Edit by phone\n");
                printf("3. Edit by email id\n");

                printf("Enter your choice: ");
                scanf("%d",&editChoice);

                editContact(&addressBook,editChoice);
                break;
            case 4:
                int deleteChoice;
                printf("Select the delete criteria:\n");
                printf("1. Delete by name\n");
                printf("2. Delete by phone number\n");
                printf("3. Delete by email id\n");

                printf("Enter your choice: ");
                scanf("%d",&deleteChoice);

                deleteContact(&addressBook,deleteChoice);
                break;
            case 5: 
                int sortChoice;         
                printf("Select sorting criteria:\n");
                printf("1. Sort by name\n");
                printf("2. Sort by phone number\n");
                printf("3. Sort by email\n");
                
                printf("Enter your choice:");
                scanf("%d", &sortChoice);
                
                listContacts(&addressBook, sortChoice);
                break;
            case 6:
                saveContactsToFile(&addressBook);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
