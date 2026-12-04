#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(AddressBook *addressBook, int sortChoice) {
    // Sort contacts based on the chosen criteria
    switch(sortChoice) {
        case 1: 
        {
            printf("\nSorting based on Name: \n");
                for(int i = 0; i < addressBook->contactCount-1; i++)
                {
                    for(int j = 0; j < addressBook->contactCount-i-1; j++)
                    {
                        if(strcmp(addressBook->contacts[j].name, addressBook->contacts[j+1].name) > 0) // Comparing names for sorting
                        {
                            // Using bubble sort for sorting the contacts
                            Contact temp = addressBook->contacts[j];
                            addressBook->contacts[j] = addressBook->contacts[j+1];
                            addressBook->contacts[j+1] = temp;
                        }
                    }
                }
            printf("Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
            for(int i = 0; i < addressBook->contactCount; i++)
                printf("%d\t\t %s\t\t %s\t\t %s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the sorted contacts
            break;
        }

        case 2: 
        {
            printf("\nSorting based on Phone number: \n");
                for(int i = 0; i < addressBook->contactCount-1; i++)
                {
                    for(int j = 0; j < addressBook->contactCount-i-1; j++)
                    {
                        if(strcmp(addressBook->contacts[j].phone, addressBook->contacts[j+1].phone) > 0) // Comparing phone numbers for sorting
                        {
                            // Using bubble sort for sorting the contacts
                            Contact temp = addressBook->contacts[j];
                            addressBook->contacts[j] = addressBook->contacts[j+1];
                            addressBook->contacts[j+1] = temp;
                        }
                    }
                }
            printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
            for(int i = 0; i < addressBook->contactCount; i++)
                printf("%d\t\t %s\t\t %s\t\t %s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the sorted contacts
            break;
        }

        case 3: 
        {
            printf("\nSorting based on Email Id: \n");
                for(int i = 0; i < addressBook->contactCount-1; i++)
                {
                    for(int j = 0; j < addressBook->contactCount-i-1; j++)
                    {
                        if(strcmp(addressBook->contacts[j].email, addressBook->contacts[j+1].email) > 0) // Comparing email ids for sorting
                        {
                            // Using bubble sort for sorting the contacts
                            Contact temp = addressBook->contacts[j];
                            addressBook->contacts[j] = addressBook->contacts[j+1];
                            addressBook->contacts[j+1] = temp;
                        }
                    }
                }
            printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
            for(int i = 0; i < addressBook->contactCount; i++)
                printf("%d\t\t %s\t\t %s\t\t %s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the sorted contacts
            break;
            }
        
        case 4: printf("\nExiting...\n");
                break;
            
        default:
                printf("\nInvalid choice. Please try again.\n");
                break;
    }
}

void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);
    loadContactsFromFile(addressBook);     // Loading contacts from file during initialization (After files)
}

void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Saving contacts to file
}

int validate_name(AddressBook *addressbook, char name_t[]) {
    // Validating the name entered by the user before saving it to the addressbook
    int i = 0;
    for(i = 0; i < strlen(name_t); i++)
    {
        if(!((name_t[i] >= 'A' && name_t[i] <= 'Z') || (name_t[i] >= 'a' && name_t[i] <= 'z') || (name_t[i] == ' ')))
        {
            printf("\nError: Name must contain only alphabets\n");
            return 0;
        }
    }
    if(strlen(name_t) < 4)
    {
        printf("\nError: Name must contain at least 4 characters\n");
        return 0;
    }
    for(i = 0; i < addressbook->contactCount; i++)
    {
        if(strcmp(addressbook->contacts[i].name, name_t) == 0)
        {
            printf("\nError: Name already exists\n");
            return 0;
        }
    }
    return 1;
}

int validate_phone(AddressBook *addressbook, char phone_t[]) {
    // Validating the phone number entered by the user before saving it to the addressbook
    int i = 0;
    for(i = 0; i < strlen(phone_t); i++)
    {
        if(!(phone_t[i] >= '0' && phone_t[i] <= '9'))
        {
            printf("\nError: Phone number must contain only digits\n");
            return 0;
        }
        if(!(phone_t[0] >= '6' && phone_t[0] <= '9'))
        {
            printf("\nError: First digit must be between 6 and 9\n");
            return 0;
        }
    }
    for(i = 0; i < addressbook->contactCount; i++)
    {
        if(strcmp(addressbook->contacts[i].phone, phone_t) == 0)
        {
            printf("\nError: Phone number already exists\n");
            return 0;
        }
    }
    if(strlen(phone_t) != 10)
    {
        printf("\nError: Phone number must contain exactly 10 digits\n");
        return 0;
    }
    return 1;
}

int validate_email(AddressBook *addressbook, char email_t[]) {
    // Validating the email id entered by the user before saving it to the addressbook
    int i = 0, flag_at = 0, flag_dot = 0, flag_atdot = 1, at_found = 0, invalid1 = 0, invalid2 = 0;
    for(i = 0; i < strlen(email_t); i++)
    {
    if(!((email_t[i] >= 'a' && email_t[i] <= 'z') || (email_t[i] >= '0' && email_t[i] <= '9') || (email_t[i] == '@') || (email_t[i] == '.')))
    {
        printf("\nError: Email Id should contain only lowercase and digits\n");
        return 0;
    }
        if(email_t[i] == '@')
            flag_at++;

        if(email_t[i] == '.')
            flag_dot++;        

        if(email_t[i] == '@' && email_t[i+1] == '.')
            invalid1 = 1;

        if(email_t[i] == '.' && email_t[i+4] != '\0')
            invalid2 = 1;
    }
    for(i = 0; i < addressbook->contactCount; i++)
    {
        if(strcmp(addressbook->contacts[i].email, email_t) == 0)
        {
            printf("\nError: Email Id already exists\n");
            return 0;
        }
    }
    if(!flag_at)
    {
        printf("\nError: Missing @\n");
        return 0;
    }
    else if(flag_at > 1)
    {
        printf("\nError: Multiple '@' symbols not allowed\n");
        return 0;
    }
    if(flag_dot > 1)
    {
        printf("\nError: Email Id should contain only one '.'\n");
        return 0;
    }
    if(invalid1)
    {
        printf("\nError: There must be atleast one character between '@' and '.' symbols\n");
        return 0;
    }
    if(invalid2)
    {
        printf("\nError: Extra characters after the domain\n");
        return 0;
    }
    for(i = 0; i < strlen(email_t); i++)
    {            
        if(email_t[i] == '@')
            at_found = 1;

        if(email_t[i] == '.' && !at_found)
        {
        flag_atdot = 0;
        break;
        }
    }
    if(!flag_atdot)
    {
        printf("\nError: '.' must appear after '@' symbol\n" );
        return 0;
    }
    return 1;
}

void createContact(AddressBook *addressBook) {
    // Creating contacts using user inputs and validating before saving
    char name_t [50], phone_t [20], email_t [50];
    if(addressBook->contactCount == MAX_CONTACTS)
        printf("Address book is full\n");
    else {
        C1:
        printf("\nEnter the Name: ");
        scanf(" %[^\n]", name_t);
        if(!validate_name(addressBook, name_t)) // Validating name
            goto C1;

        strcpy(addressBook->contacts[addressBook->contactCount].name, name_t); // Copying the validated name to the addressbook
                
        C2:
        printf("\nEnter the Phone number: ");
        scanf(" %[^\n]", phone_t);
        if(!validate_phone(addressBook, phone_t)) // Validating phone number
            goto C2;

        strcpy(addressBook->contacts[addressBook->contactCount].phone, phone_t); // Copying the validated phone number to the addressbook
            
        C3:
        printf("\nEnter the Email Id: ");
        scanf(" %[^\n]", email_t);
        if(!validate_email(addressBook, email_t)) // Validating email id
            goto C3;

        strcpy(addressBook->contacts[addressBook->contactCount].email, email_t); // copying the validated email id to the addressbook
            
        printf("\nContact created successfully\n");
        addressBook->contactCount++;
    }
}

void searchContact(AddressBook *addressBook, int searchChoice) {
    // Searching contacts based on the chosen criteria
    char str[50]; int count;
    switch(searchChoice) {
        case 1: 
        {
            printf("\nSearching based on Name: \n");
            printf("Enter the contact name to be searched: ");
            scanf(" %[^\n]", str);
            count = 0;
            printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].name, str)) // Checking for similar names in the contacts
                {
                    printf("%d\t\t %s\t\t %s\t\t %s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the similar contacts             
                    count++;
                }
            }
            if(!count)
                printf("\nContact not found\n");
            break;
        }

        case 2: 
        {
            printf("\nSearching based on Phone number: \n");
            printf("Enter the contact phone to be searched: ");
            scanf(" %[^\n]", str);
            count = 0;
            printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].phone, str)) // Checking for similar phone numbers in the contacts
                 {
                    printf("%d\t\t %s\t\t %s\t\t %s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the similar contacts
                    count++;
                }
            }
            if(!count)
                printf("Contact not found\n");
            break;
        }

        case 3: 
        {
            printf("\nSearching based on Email Id: \n");
            printf("Enter the contact email to be searched: ");
            scanf(" %[^\n]", str);
            count = 0;
            printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
            for(int i = 0; i < addressBook->contactCount; i++)
            {
                if(strstr(addressBook->contacts[i].email, str)) // Checking for similar email ids in the contacts
                {
                    printf("%d\t\t %s\t\t %s\t\t %s\n", i+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the similar contacts
                    count++;
                }
            }
            if(!count)
                printf("Contact not found\n");
            break;
        }

        case 4: printf("\nExiting...\n");
                break;

        default:
                printf("\nInvalid choice. Please try again.\n");
                break;
    }
}

void edit_name(AddressBook *addressBook, int arr_name[], int count) {
    // Editing the user selected name from a list of similar names
    int i = 0, j = 0, choice = 0;
    char name[50];
    printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
    for(j = 0; j < count; j++)
    {
        i = arr_name[j]; // Getting the actual indices of the contacts having similar names
        printf("%d\t\t %s\t\t %s\t\t %s\n", j+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the similar contacts
    }
    EN1:
    printf("\nChoose the index of the contact you want to edit: ");
    if(!scanf("%d", &choice)) // Validating user choice if it's an integer
    {
        printf("\nError: Invalid input\n");
        scanf("%*s");
        goto EN1;
    }
    if(choice < 1 || choice > count)
    {
        printf("\nError: Invalid input\n");
        goto EN1;
    }
    EN2:
    printf("\nEnter the name to be updated: ");
    scanf(" %[^\n]", name);
    if(!validate_name(addressBook, name)) // Validating the name before updating 
        goto EN2;
                    
    strcpy(addressBook->contacts[arr_name[choice-1]].name, name); // Copying the validated name to the addressbook
    printf("\nContact edited successfully\n");
}

void edit_phone(AddressBook *addressBook, int arr_phone[], int count) {
    // Editing the user selected phone number from a list of similar phone numbers
    int i = 0, j = 0, choice = 0;
    char phone[50];
    printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
    for(j = 0; j < count; j++)
    {
        i = arr_phone[j]; // Getting the actual indices of the contacts having similar phone numbers
        printf("%d\t\t %s\t\t %s\t\t %s\n", j+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the similar contacts
    }
    EP1:
    printf("\nChoose the index of the contact you want to edit: ");
    if(!scanf("%d", &choice)) // Validating user choice if it's an integer
    {
        printf("\nError: Invalid input\n");
        scanf("%*s");
        goto EP1;
    }
    if(choice < 1 || choice > count)
    {
        printf("\nError: Invalid input\n");
        goto EP1;
    }
    EP2:
    printf("\nEnter the phone number to be updated: ");
    scanf(" %[^\n]", phone);
    if(!validate_phone(addressBook, phone)) // Validating the phone number before updating
        goto EP2;
                    
    strcpy(addressBook->contacts[arr_phone[choice-1]].phone, phone); // Copying the validated phone number to the addressbook
    printf("\nContact edited successfully\n");
}

void edit_email(AddressBook *addressBook, int arr_email[], int count) {
    // Editing the user selected email id from a list of similar email ids
    int i = 0, j = 0, choice = 0;
    char email[50];
    printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
    for(j = 0; j < count; j++)
    {
        i = arr_email[j]; // Getting the actual indices of the contacts having similar email ids
        printf("%d\t\t %s\t\t %s\t\t %s\n", j+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the similar contacts
    }
    EE1:
    printf("\nChoose the index of the contact you want to edit: ");
    if(!scanf("%d", &choice)) // Validating user choice if it's an integer
    {
        printf("\nError: Invalid input\n");
        scanf("%*s");
        goto EE1;
    }
    if(choice < 1 || choice > count)
    {
        printf("\nError: Invalid input\n");
        goto EE1;
    }
    EE2:
    printf("\nEnter the email id to be updated: ");
    scanf(" %[^\n]", email);
    if(!validate_email(addressBook, email)) // Validating the email id before updating
        goto EE2;
                    
    strcpy(addressBook->contacts[arr_email[choice-1]].email, email); // Copying the validated email id to the addressbook
    printf("\nContact edited successfully\n");
}

void editContact(AddressBook *addressBook, int editChoice) {
    // Editing contacts based on the chosen criteria
    char name_t[50], phone_t[20], email_t[50]; 
    int i = 0, arr_name[50], arr_phone[20], arr_email[50], count;
    switch(editChoice) {
        case 1: 
        {
            printf("\nEdit by name: \n");
            E1:
            printf("Enter the contact name to be edited: ");
            scanf(" %[^\n]", name_t);
            count = 0;
            for(i = 0; i < addressBook->contactCount; i++)
            {   
                if(strstr(addressBook->contacts[i].name, name_t)) // Checking for similar names in the contacts
                {
                    arr_name[count] = i; // Storing the actual indices of the contacts having similar names to the array
                    count++;  
                }
            }
            if(!count)
            {
                printf("\nError: Contact not found\n");
                goto E1;
            }
            else
                edit_name(addressBook, arr_name, count); // Function call for editing the name
            break;
        }

        case 2: 
        {
            printf("\nEdit by Phone number: \n");
            E2:
            printf("Enter the phone number to be edited: ");
            scanf(" %[^\n]", phone_t);
            count = 0;
            for(i = 0; i < addressBook->contactCount; i++)
            {   
                if(strstr(addressBook->contacts[i].phone, phone_t)) // Checking for similar phone numbers in the contacts
                {
                    arr_phone[count] = i; // Storing the actual indices of the contacts having similar phone numbers to the array
                    count++;  
                }
            }
            if(!count)
            {
                printf("\nError: Contact not found\n");
                goto E2;
            }
            else
                edit_phone(addressBook, arr_phone, count); // Function call for editing the phone number
            break;
        }

        case 3: 
        {
            printf("\nEdit by email id: \n");
            E3:
            printf("Enter the email id to be edited: ");
            scanf(" %[^\n]", email_t);
            count = 0;
            for(i = 0; i < addressBook->contactCount; i++)
            {   
                if(strstr(addressBook->contacts[i].email, email_t)) // Checking for similar email ids in the contacts
                {
                    arr_email[count] = i; // Storing the actual indices of the contacts having similar email ids to the array
                    count++;  
                }
            }
            if(!count)
            {
                printf("\nError: Contact not found\n");
                goto E3;
            }
            else
                edit_email(addressBook, arr_email, count); // Function call for editing the email id
            break;
        }

        case 4: printf("\nExiting...\n");
                break;

        default:
                printf("\nInvalid choice. Please try again.\n");
                break;
    }
}

void delete(AddressBook *addressBook, int arr[], int count) {
    // Deleting the user selected contact from a list of similar contacts
    int i = 0, j = 0, choice = 0; char confirm;
    printf(" Index\t\t\tName\t\t\tPhone\t\t\tEmail\n");
    for(j = 0; j < count; j++)
    {
        i = arr[j]; // Getting the actual indices of the similar contacts
        printf("%d\t\t %s\t\t %s\t\t %s\n", j+1, addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Listing the similar contacts
    }
    DN1:
    printf("\nChoose the index of the contact you want to delete: ");
    if(!scanf("%d", &choice)) // Validating user choice if it's an integer
    {
        printf("\nError: Invalid input\n");
        scanf("%*s");
        goto DN1;
    }
    if(choice < 1 || choice > count)
    {
        printf("\nError: Invalid input\n");
        goto DN1;
    }
    else {
        DN2:
        printf("Are you sure you want to delete the contact?(y/n)\n"); // Asking for confirmation before deleting the contact
        if(!scanf(" %c", &confirm)) // Validating user choice if it's an integer
        {
            printf("\nError: Invalid input\n");
            scanf("%*s");
            goto DN2;
        }
        if(!(confirm == 'y' || confirm == 'Y' || confirm == 'n' || confirm == 'N'))
        {
        printf("\nError: Invalid input\n");
        goto DN2;
        }
        else if(confirm == 'n' || confirm == 'N')
            return;
        else {
        
            for( i = arr[choice-1]; i < addressBook->contactCount-1; i++)
                addressBook->contacts[i] = addressBook->contacts[i+1]; // Shifting the the remaining contacts to overwrite the deleted contact

            addressBook->contactCount--;
        }
    }
    printf("\nContact deleted successfully\n");
}

void deleteContact(AddressBook *addressBook, int deleteChoice) {
    // Deleting a contact based on the chosen criteria
   char name_t[50], phone_t[20], email_t[50];
    int i = 0, arr[50], count;
    switch(deleteChoice) {
        case 1: 
        {
            printf("\nDelete by name: \n");
            D1:
            printf("Enter the name of the contact to be deleted: ");
            scanf(" %[^\n]", name_t);
            count = 0;
            for(i = 0; i < addressBook->contactCount; i++)
            {   
                if(strstr(addressBook->contacts[i].name, name_t)) // Checking for similar names in the contacts
                {
                    arr[count] = i; // Storing the actual indices of the contacts having similar names to the array
                    count++;  
                }
            }
            if(!count)
            {
                printf("\nError: Contact not found\n");
                goto D1;
            }
            else
                delete(addressBook, arr, count); // Function call for deleting the contact
            break;
        }

        case 2: 
        {
            printf("\nDelete by phone number: \n");
            D2:
            printf("Enter the phone number of the contact to be deleted: ");
            scanf(" %[^\n]", phone_t);
            count = 0;
            for(i = 0; i < addressBook->contactCount; i++)
            {   
                if(strstr(addressBook->contacts[i].phone, phone_t)) // Checking for similar phone numbers in the contacts
                {
                    arr[count] = i; // Storing the actual indices of the contacts having similar phone numbers to the array
                    count++;  
                }
            }
            if(!count)
            {
                printf("\nError: Contact not found\n");
                goto D2;
            }
            else
                delete(addressBook, arr, count); // Function call for deleting the contact
            break;
        }

        case 3: 
        {
            printf("\nDelete by email id: \n");
            D3:
            printf("Enter the email id of the contact to be deleted: ");
            scanf(" %[^\n]", email_t);
            count = 0;
            for(i = 0; i < addressBook->contactCount; i++)
            {   
                if(strstr(addressBook->contacts[i].email, email_t)) // Checking for similar email ids in the contacts
                {
                    arr[count] = i; // Storing the actual indices of the contacts having similar email ids to the array
                    count++;  
                }
            }
            if(!count)
            {
                printf("\nError: Contact not found\n");
                goto D3;
            }
            else
                delete(addressBook, arr, count); // Function call for deleting the contact
            break;
        }

        case 4: printf("\nExiting...\n");
                break;

        default:
                printf("\nInvalid choice. Please try again.\n");
                break;
    }
}
