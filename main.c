/*
Project: Address Book
Author: Shashank
Batch ID: 25040_10
Date: 02 February 2026
Description: A simple address book program to Create, Search, Edit, Delete, List and save contacts in .txt or .csv format.
*/  
#include <stdio.h>
#include "contact.h"
//int ind[100];
int main() {
    int choice;
    AddressBook addressBook;
    initialize(&addressBook); // Initialize the address book

    do {
        printf("\n--------------Address Book Menu--------------\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
    	printf("6. Save contacts and Exit\n");	
        printf("----------------**********---------------------\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                createContact(&addressBook);
                break;
            case 2:
                searchContact(&addressBook);
                break;
            case 3:
                editContact(&addressBook);
                break;
            case 4:
                deleteContact(&addressBook);
                break;
            case 5:          
               listContacts(&addressBook);
                break;
            case 6:
                printf("\n");
                saveContactsToFile(&addressBook);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice !=6);
    
       return 0;
}
