#ifndef CONTACT_H
#define CONTACT_H

/*=============================================================================
 * File: contact.h
 * Description:
 *  Header file for the Address Book application.
 *  This file defines data structures, constants, and function prototypes
 *  required to manage contacts such as creating, searching, editing,
 *  deleting, listing, and saving contact information.
 *
 *  The AddressBook maintains a fixed-size list of contacts stored in memory.
 *============================================================================*/

/* Maximum number of contacts supported */
#define MAX_CONTACTS 100

/*=============================================================================
 * Structure: Contact
 * Description:
 *  Represents a single contact entry in the address book.
 *  Stores basic contact details such as name, phone number, and email ID.
 *============================================================================*/
typedef struct {
    char name[50];     /* Contact name */
    char phone[20];    /* Contact phone number */
    char email[50];    /* Contact email address */
} Contact;

/*=============================================================================
 * Structure: AddressBook
 * Description:
 *  Represents the address book containing multiple contacts.
 *  'contacts' holds the list of Contact entries.
 *  'contactCount' tracks the current number of stored contacts.
 *============================================================================*/
typedef struct {
    Contact contacts[MAX_CONTACTS];
    int contactCount;
} AddressBook;

 /* Function Prototypes */

/* Initialize the address book (reset contact count, load data if needed) */
void initialize(AddressBook *addressBook);

/* Create and add a new contact to the address book */
void createContact(AddressBook *addressBook);

/* Search for a contact by name, phone, or email */
void searchContact(AddressBook *addressBook);

/* Edit an existing contact's details */
void editContact(AddressBook *addressBook);

/* Delete a contact from the address book */
void deleteContact(AddressBook *addressBook);

/* Display all contacts stored in the address book */
void listContacts(AddressBook *addressBook);

/* Save all contacts to persistent storage and exit the application */
void saveAndExit(AddressBook *addressBook);

#endif /* CONTACT_H */

