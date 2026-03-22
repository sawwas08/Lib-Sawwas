#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include "../../../log-util/log-util.h"

/// <summary>
/// LINKED LISTS:
///	<para>--createNode() </para>
///	<para>--push() </para>
///	<para>--pushBack() </para>
///	<para>--printList()	</para>
///	</summary>
namespace ll {
	   
	/// <summary>
	/// Struct for a node in a linked list,
	/// </summary>
	/// <param name="value">int data in this node</param>
	/// <param name="next">Node* to the next node in the list</param>
	template<typename T>
	struct link {
        link<T>* previous;
		T data;
		link<T>* next;
	};

    /*
	/// <summary>
	/// create a node of a linked list.
	/// </summary>
	/// <param name="inData:">integer value of the data in the node</param>
	/// <returns> Returns a pointer to the head of a user-defined type node</returns>
	template<typename T>
	Node<T>* createNode(const T& inData);

	/// <summary>
	/// replace head with a new node, shift all nodes down one from the new head.
	/// </summary>
	/// <param name="headRef">reference to the HEAD node</param>
	/// <param name="newData">int data to put in new head node</param>
	template<typename T>
	void push(Node<T>*& headRef, const T& newData);
	
	/// <summary>
	/// push a new node onto the back of the list, leave all pre-existing nodes in place.
	/// </summary>
	/// <param name="headRef">reference to the HEAD node</param>
	/// <param name="newData">int data to put in new head node</param>
	template<typename T>
	void pushBack(Node<T>*& headRef, const T& newData);

	/// <summary>
	/// iterates in incrementing index order through the linked list
	/// </summary>
	/// <param name="head">pass variable name of the head node</param>
	template<typename T>
	void printList(Node<T>*& head);
	*/

    template<typename T>
    link<T>* createLink(const T& inData) {
        // Dynamically allocate memory for a new link
        link<T>* newLink = new link<T>;
        newLink->data = inData;
        newLink->next = nullptr; // New link initially points to NULL
        return newLink;
    }

    template<typename T>
    void push(link<T>*& head, const T& newData) {
        if (head == nullptr) { logger::LogWarningW("headRef of the linked list is NULL!"); return; } // Check for valid list
        link<T>* newLink = createLink(newData);
        newLink->next = head; // Link the new link to the old head
        head = newLink;       // Update the head pointer to the new link
    }

    template<typename T>
    void pushBack(link<T>*& head, const T& newData) {
        if (head == nullptr) { logger::LogWarningW( "head pointer of the linked list is NULL!" ); return; } // Check for valid list
        link<T>* current = head;             // Traverse the list to find the furthest link which should have a NULL next ptr
        while (current->next != nullptr) {
            current = current->next;
        }
        link<T>* newLink = createLink(newData); // Place new link at the back of the list
        if (!newLink) {
            logger::LogWarningW("Failed to allocate new link!");
            return;
        }
        current->next = newLink;
    }

    template<typename T>
    void printList(link<T>* head, int order) {
        if (head == nullptr) { logger::LogWarningW("Cannot Print Linked List: List is nullptr"); return; } // Check for valid list
        link<T>* current = head;
        std::cout << "Contents of LL:" << std::endl;
        switch (order) {
        default: // Head to Back printing, fastest
            while (current != nullptr) {
                std::cout << current->data << std::endl;
                //printf("%d -> ", current->data);
                current = current->next;
            }
            break;
        case 1: // Back to Head printing, same as otherwise
            std::cout << "IMPLEMENT BACKWARDS PRINTING AND SENTINEL NODE, IDIOT" << std::endl;
            while (current != nullptr) {
                std::cout << current->data << std::endl;
                //printf("%d -> ", current->data);
                current = current->next;
            }
            break;
        }
        // TODO: handle node traversal from node x to the head or tail. To detect sentinel implement boolean or look into binary typedefs
        printf("NULL\n");
    }
    template<typename T>
    int memberCount(link<T>* head) {
        if (head == nullptr) { logger::LogWarningW("headRef of the linked list is NULL!"); return NULL; } // Check for valid list
        int counter = 0;
        link<T>* current = head;
        while (current != nullptr) {
            counter++;
            current = current->next;
            logger::LogW("while loop ran once");
        }
        return counter;
    }

    template<typename T>
    void freeList(link<T>*& head) {
        std::cout << "freelist called!" << std::endl;
        if (head == nullptr) { logger::LogWarningW("headRef of the linked list is NULL!"); return; } // Check for valid list
        link<T>* current = head;
        while (current != nullptr) {
            link<T>* temp = current->next;
            T delValue = current->data;
            free(current);
            std::cout << "deleted link with type: " << typeid(T).name() << "Value: " << delValue << std::endl;
            current = temp;
        }
        head = nullptr;
        return;
    }
}