/******************************************************************************
 * File: main.c
 * Description:
 *  Entry point of the Address Book application.
 *  Displays a menu-driven interface to perform operations such as:
 *    - Create a new contact
 *    - Search existing contacts
 *    - Edit contact details
 *    - Delete a contact
 *    - List all contacts
 *    - Save contacts to file
 *
 *  The program runs in a loop until the user chooses to exit.
 ******************************************************************************/

#include <stdio.h>
#include "contact.h"

int main() 
{
    int choice;                 // Stores user's menu choice
    AddressBook addressBook;    // AddressBook structure instance

    /* Initialize address book and load contacts from file */
    initialize(&addressBook);

    /* Menu-driven loop */
    do 
    {
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);   // Read user's choice

        /* Perform operation based on selected menu option */
        switch (choice) 
        {
            case 1:
                /* Add a new contact */
                createContact(&addressBook);
                break;

            case 2:
                /* Search for an existing contact */
                searchContact(&addressBook);
                break;

            case 3:
                /* Edit an existing contact */
                editContact(&addressBook);
                break;

            case 4:
                /* Delete a contact */
                deleteContact(&addressBook);
                break;

            case 5:
                /* Display all contacts */
                listContacts(&addressBook);
                break;

            case 6:
                /* Save contacts to file */
                printf("Saving contacts...\n");
                saveAndExit(&addressBook);
                break;

            case 7:
                /* Exit the program */
                printf("Exiting Address Book...\n");
                break;

            default:
                /* Handle invalid menu input */
                printf("Invalid choice. Please try again.\n");
        }

    } while (choice != 7);   // Loop until user selects Exit option

    return 0;   // Successful program termination
}

