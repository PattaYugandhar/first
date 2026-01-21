/******************************************************************************
 * File: contact.c
 * Description:
 *  This file contains the implementation of an Address Book application.
 *  It supports operations such as:
 *    - Initializing contacts from a file
 *    - Creating new contacts
 *    - Listing all contacts
 *    - Searching contacts
 *    - Editing existing contacts
 *    - Deleting contacts
 *    - Saving contacts back to a file
 *
 *  Contacts are stored in memory using an AddressBook structure and
 *  persisted in a text file using comma-separated values.
 ******************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"

/******************************************************************************
 * Function: listContacts
 * Description:
 *  Displays all contacts currently stored in the address book.
 *  Prints serial number, name, phone number, and email ID.
 ******************************************************************************/
void listContacts(AddressBook *addressBook) 
{
    /* Check if there are any contacts */
    if (addressBook->contactCount != 0)
    {
        printf("Listing all contacts:\n");
        printf("S.No\tName\t\t\tPhone Number\t\t\tEmail ID\n");
	printf("\n");
        /* Loop through all stored contacts */
        for (int i = 0; i < addressBook->contactCount; i++)
        {
            printf("%d.", i + 1);                               // Serial number
            printf("\t%s\t\t", addressBook->contacts[i].name);   // Name
            printf("\t%s\t\t", addressBook->contacts[i].phone);  // Phone
            printf("\t%s\n", addressBook->contacts[i].email);  // Email
            //printf("\n");
        }
    }
    else
    {
        /* No contacts available */
        printf("No contacts found\n");
        return;
    }
}

/******************************************************************************
 * Function: initialize
 * Description:
 *  Initializes the address book.
 *  Loads contacts from "file.txt" into memory if the file exists.
 ******************************************************************************/
void initialize(AddressBook *addressBook) 
{
    addressBook->contactCount = 0;  // Reset contact count

    FILE *file = fopen("file.txt", "r");  // Open file in read mode
    if (file == NULL)
    {
        printf("File not exist\n");
        return;
    }

    char new[200];  // Buffer to store each line from file

    /* Read each line until EOF */
    while (fscanf(file, "%[^\n]", new) == 1)
    {
        /* Tokenize the line using comma as delimiter */
        char *name  = strtok(new, ",");
        char *phone = strtok(NULL, ",");
        char *email = strtok(NULL, "\n");

        /* Validate tokens and capacity */
        if (name && phone && email && addressBook->contactCount < MAX_CONTACTS)
        {
            strcpy(addressBook->contacts[addressBook->contactCount].name, name);
            strcpy(addressBook->contacts[addressBook->contactCount].phone, phone);
            strcpy(addressBook->contacts[addressBook->contactCount].email, email);
            addressBook->contactCount++;
        }

        /* Skip newline character */
        fseek(file, 1, SEEK_CUR);
    }

    fclose(file);  // Close the file
}

/******************************************************************************
 * Function: saveAndExit
 * Description:
 *  Saves all contacts from memory into "file.txt" and exits.
 ******************************************************************************/
void saveAndExit(AddressBook *addressBook)
{
    FILE *file = fopen("file.txt", "w");
    if (file == NULL)
    {
        printf("Error: Could not open file\n");
        return;
    }

    /* Write each contact as CSV */
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(file, "%s,", addressBook->contacts[i].name);
        fprintf(file, "%s,", addressBook->contacts[i].phone);
        fprintf(file, "%s\n", addressBook->contacts[i].email);
    }

    fclose(file);
    printf("Contacts saved to file successfully\n");
}

/******************************************************************************
 * Function: createContact
 * Description:
 *  Adds a new contact to the address book after validating:
 *   - Unique name
 *   - Unique phone number (10 digits)
 *   - Unique and valid email ID
 ******************************************************************************/
void createContact(AddressBook *addressBook)
{
    char nam[50], phoneno[20], mailid[20];
    int flag = 0, flag1 = 0, flag2 = 0, i;

    /* Read name */
    printf("Enter the new contact Name\n");
    getchar();
    scanf("%[^\n]", nam);

    /* Read phone number */
    printf("Enter the new contact phone no\n");
    getchar();
    scanf("%[0-9]", phoneno);

    /* Read email ID */
    printf("Enter the new contact mailid\n");
    getchar();
    scanf("%[^\n]", mailid);

    /* Check duplicate name */
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if (strcmp(addressBook->contacts[i].name, nam) == 0)
        {
            printf("Invalid input: Name already exists\n");
            return;
        }
    }
    flag = 1;

    /* Validate phone number */
    if (strlen(phoneno) == 10)
    {
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].phone, phoneno) == 0)
            {
                printf("Invalid input: Phone number already exists\n");
                return;
            }
        }
    }
    else
    {
        printf("Invalid input: Phone number should be exactly 10 digits\n");
        return;
    }
    flag1 = 1;

    /* Validate email format */
    if (strchr(mailid, '@') && strstr(mailid, "."))
    {
        for (i = 0; i < addressBook->contactCount; i++)
        {
            if (strcmp(addressBook->contacts[i].email, mailid) == 0)
            {
                printf("Invalid input: Email already exists\n");
                return;
            }
        }
    }
    else
    {
        printf("Invalid input: Invalid email format\n");
        return;
    }
    flag2 = 1;

    /* Add contact if all validations pass */
    if (flag && flag1 && flag2)
    {
        strcpy(addressBook->contacts[addressBook->contactCount].name, nam);
        strcpy(addressBook->contacts[addressBook->contactCount].phone, phoneno);
        strcpy(addressBook->contacts[addressBook->contactCount].email, mailid);
        addressBook->contactCount++;
        printf("Contact added successfully\n");
    }
}

/******************************************************************************
 * Function: searchContact
 * Description:
 *  Searches for contacts in the address book based on user-selected criteria:
 *   1. Name
 *   2. Email ID
 *
 *  The function supports partial matching using substring search.
 ******************************************************************************/
void searchContact(AddressBook *addressBook) 
{
    int option, i;
    int matchCount = 1;   // Used to number matching contacts
    int found = 0;        // Flag to check if any contact is found

    /* Ask user for search criteria */
    printf("Enter which contact you want based on 1.Name, 2.Email ID: ");
    scanf("%d", &option);
    getchar();  // Clear newline from input buffer

    switch (option)
    {
        case 1: /* Search by Name */
        {
            char name[20];
            printf("Enter the name of the contact you want: ");
            scanf("%[^\n]", name);
            getchar();

            /* Iterate through all contacts */
            for (i = 0; i < addressBook->contactCount; i++)
            {
                /* Check if entered name is a substring of stored name */
                if (strstr(addressBook->contacts[i].name, name))
                {
                    printf("%d. Name: %s\t", matchCount,
                           addressBook->contacts[i].name);
                    printf("Phone: %s\t",
                           addressBook->contacts[i].phone);
                    printf("Email: %s\n",
                           addressBook->contacts[i].email);

                    matchCount++;
                    found = 1;
                }
            }

            if (!found)
            {
                printf("Contact not found.\n");
            }
            break;
        }

        case 2: /* Search by Email */
        {
            char email[20];
            printf("Enter the email ID of the contact you want: ");
            scanf("%s", email);
            getchar();

            for (i = 0; i < addressBook->contactCount; i++)
            {
                /* Substring match for email */
                if (strstr(addressBook->contacts[i].email, email))
                {
                    printf("Name: %s\t",
                           addressBook->contacts[i].name);
                    printf("Phone: %s\t",
                           addressBook->contacts[i].phone);
                    printf("Email: %s\n",
                           addressBook->contacts[i].email);
                    found = 1;
                }
            }

            if (!found)
            {
                printf("Contact not found.\n");
            }
            break;
        }

        default:
            printf("Invalid option selected.\n");
    }
}

/******************************************************************************
 * Function: editContact
 * Description:
 *  Allows the user to edit an existing contact by:
 *   1. Searching via Name
 *   2. Searching via Email ID
 *
 *  User can edit:
 *   - Name
 *   - Phone Number
 *   - Email ID
 *
 *  Duplicate entries and invalid inputs are validated.
 ******************************************************************************/
void editContact(AddressBook *addressBook)
{
    int choice, i, editOption;
    int index = -1;       // Stores index of selected contact
    int count = 1;        // Used for numbering search results
    int updated = 0;      // Flag to ensure at least one edit is done

    printf("Select which contact you want to edit based on:\n1. Name\n2. Email\n");
    scanf("%d", &choice);
    getchar();

    switch (choice)
    {
        case 1: /* Edit by Name */
        {
            char name[30], newValue[30];
            printf("Enter contact name to edit: ");
            scanf("%[^\n]", name);
            getchar();

            /* Display matching contacts */
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strstr(addressBook->contacts[i].name, name))
                {
                    printf("%d. Name: %s\tPhone: %s\tEmail: %s\n",
                           count,
                           addressBook->contacts[i].name,
                           addressBook->contacts[i].phone,
                           addressBook->contacts[i].email);
                    count++;
                }
            }

            if (count == 1)
            {
                printf("Name not found.\n");
                return;
            }

            /* Select which contact to edit */
            printf("Enter contact number: ");
            scanf("%d", &editOption);

            count = 1;
            for (i = 0; i < addressBook->contactCount; i++)
            {
                if (strstr(addressBook->contacts[i].name, name))
                {
                    if (count == editOption)
                    {
                        index = i;
                        break;
                    }
                    count++;
                }
            }

            if (index == -1)
            {
                printf("Invalid selection.\n");
                return;
            }

            /* Editing menu */
            do
            {
                printf("Edit:\n1. Name\n2. Phone\n3. Email\n");
                scanf("%d", &editOption);
                getchar();

                switch (editOption)
                {
                    case 1:
                        printf("Enter new name: ");
                        scanf("%[^\n]", newValue);
                        strcpy(addressBook->contacts[index].name, newValue);
                        updated = 1;
                        break;

                    case 2:
                        printf("Enter new phone number: ");
                        scanf("%[0-9]", newValue);
                        if (strlen(newValue) == 10)
                        {
                            strcpy(addressBook->contacts[index].phone, newValue);
                            updated = 1;
                        }
                        else
                        {
                            printf("Invalid phone number.\n");
                        }
                        break;

                    case 3:
                        printf("Enter new email: ");
                        scanf("%s", newValue);
                        if (strchr(newValue, '@') && strstr(newValue, "."))
                        {
                            strcpy(addressBook->contacts[index].email, newValue);
                            updated = 1;
                        }
                        else
                        {
                            printf("Invalid email format.\n");
                        }
                        break;

                    default:
                        printf("Invalid option.\n");
                }
            } while (!updated);

            printf("Contact edited successfully.\n");
            break;
        }

        default:
            printf("Invalid option.\n");
    }
}

/******************************************************************************
 * Function: deleteContact
 * Description:
 *  Deletes a contact from the address book using:
 *   1. Name
 *   2. Phone Number
 *   3. Email ID
 *
 *  After deletion, remaining contacts are shifted to maintain continuity.
 ******************************************************************************/
void deleteContact(AddressBook *addressBook)
{
    int option, i, j;
    int count = 1, select, index = -1;

    printf("Enter contact to delete based on:\n1. Name\n2. Phone\n3. Email\n");
    scanf("%d", &option);
    getchar();

    char key[30];

    printf("Enter value: ");
    scanf("%[^\n]", key);
    getchar();

    /* Display matching contacts */
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((option == 1 && strstr(addressBook->contacts[i].name, key)) ||
            (option == 2 && strstr(addressBook->contacts[i].phone, key)) ||
            (option == 3 && strstr(addressBook->contacts[i].email, key)))
        {
            printf("%d. Name: %s\tPhone: %s\tEmail: %s\n",
                   count,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            count++;
        }
    }

    if (count == 1)
    {
        printf("Contact not found.\n");
        return;
    }

    /* Select contact to delete */
    printf("Enter contact number to delete: ");
    scanf("%d", &select);

    count = 1;
    for (i = 0; i < addressBook->contactCount; i++)
    {
        if ((option == 1 && strstr(addressBook->contacts[i].name, key)) ||
            (option == 2 && strstr(addressBook->contacts[i].phone, key)) ||
            (option == 3 && strstr(addressBook->contacts[i].email, key)))
        {
            if (count == select)
            {
                index = i;
                break;
            }
            count++;
        }
    }

    if (index == -1)
    {
        printf("Invalid selection.\n");
        return;
    }

    /* Shift contacts to delete selected entry */
    for (j = index; j < addressBook->contactCount - 1; j++)
    {
        addressBook->contacts[j] = addressBook->contacts[j + 1];
    }

    addressBook->contactCount--;
    printf("Contact deleted successfully.\n");
}

