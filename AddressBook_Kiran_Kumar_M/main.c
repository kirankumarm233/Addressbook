/* 

DOCUMENTATION:
NAME        : Kiran Kumar M
ID          : 26012_084
START DATE  : 09/07/2026
END DATE    : 28/07/2026
DESCRIPTION : Project 1 - Address Book

SAMPLE INPUT AND SAMPLE OUTPUT

Sample 1: Valid Input

INPUT:

Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit

Enter your choice: 1

Enter the Name: Kiran Kumar M
Enter the Phone number: 9380320951
Enter the Email Id: kiranmkk106@gmail.com

OUTPUT: 

Contact created successfully

Sample 2: Invalid Email

INPUT:

Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Exit

Enter your choice: 1

Enter the Name: Kiran Kumar M
Enter the Phone number: 9380320951
Enter the Email Id: kiranmkk106@gmail.com12
Enter the Email Id: kiranmkk106@gmail.com

OUTPUT: 

Error: Extra characters after the domain

Contact created successfully

*/

#include <stdio.h>
#include "contact.h"

int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book by loading the contacts from file

    do {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        if(scanf("%d", &choice) != 1) // Validating user choice if it's an integer
        {
            scanf("%*s");
            choice = 0;
        }
        
        switch (choice) {
            case 1: 
            {
                createContact(&addressBook); // Function call for creating a contact
                break;
            }
            case 2:
            {
                printf("\nSelect search criteria:\n");
                printf("1. Search by Name\n");
                printf("2. Search by Phone number\n");
                printf("3. Search by Email Id\n");
                printf("4. Exit\n");
                printf("Enter your choice: ");
                int searchChoice;
                if(scanf("%d", &searchChoice) != 1) // validating user choice if it's an integer
                {
                    scanf("%*s");
                    searchChoice = 0;
                }
                searchContact(&addressBook, searchChoice); // Function call for searching a contact
                break;
            }
            case 3:
            {
                printf("\nSelect edit criteria:\n");
                printf("1. Edit by Name\n");
                printf("2. Edit by Phone number\n");
                printf("3. Edit by Email Id\n");
                printf("4. Exit\n");
                printf("Enter your choice: ");
                int editChoice;
                if(scanf("%d", &editChoice) != 1) // Validating user choice if it's an integer
                {
                    scanf("%*s");
                    editChoice = 0;
                }
                editContact(&addressBook, editChoice); // Function call for editing a contact
                break;
            }
            case 4:
            {
                printf("\nSelect delete criteria:\n");
                printf("1. Delete by Name\n");
                printf("2. Delete by Phone number\n");
                printf("3. Delete by Email Id\n");
                printf("4. Exit\n");
                printf("Enter your choice: ");
                int deleteChoice;
                if(scanf("%d", &deleteChoice) != 1) // Validating user choice if it's an integer
                {
                    scanf("%*s");
                    deleteChoice = 0;
                }
                deleteContact(&addressBook, deleteChoice); // Function call for deleting a contact
                break;
            }
            case 5:
            {
                printf("\nSelect sort criteria:\n");
                printf("1. Sort by Name\n");
                printf("2. Sort by Phone number\n");
                printf("3. Sort by Email Id\n");
                printf("4. Exit\n");
                printf("Enter your choice: ");
                int sortChoice;
                if(scanf("%d", &sortChoice) != 1) // Validating user choice if it's an integer
                {
                    scanf("%*s");
                    sortChoice = 0;
                }
                listContacts(&addressBook, sortChoice); // Function call for listing/Sorting all contacts
                break;
            }
            case 6:
            {
                printf("\nSaving and Exiting...\n");
                saveAndExit(&addressBook); // Saving the changes to the file
                break;
            }
            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice != 6);
    
    return 0;
}
