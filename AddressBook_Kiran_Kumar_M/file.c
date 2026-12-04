#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    // Saving contacts in the addresssbook to the file
    FILE *fptr;
    if((fptr = fopen("contact.csv", "w")) == NULL) // Open the file in write mode
    {
        fprintf(stderr,"File not found\n");
        return;
    }

    for(int i = 0; i < addressBook->contactCount; i++)
     fprintf(fptr,"%s, %s, %s\n", addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email); // Writing the contacts to the file
    
     fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) {
    // Loading contacts from the file into the addressbook 
    FILE *fptr;
    if((fptr = fopen("contact.csv", "r")) == NULL) // Open the file in read mode
    {
        fprintf(stderr,"File not found\n");
        return;
    }
    // Reading the contacts from the file
    while((fscanf(fptr,"%[^,], %[^,], %[^\n]\n", addressBook->contacts[addressBook->contactCount].name, addressBook->contacts[addressBook->contactCount].phone, addressBook->contacts[addressBook->contactCount].email)) == 3)
        addressBook->contactCount++;

    fclose(fptr);
}
