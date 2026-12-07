#include "ixlist.h"

void ixlist_init(ixlist * list) {
	list->next = list->prev = list;
}

bool ixlist_isEmpty(ixlist * list) {
	return list == list->next;
}

void ixlist_insertAfter(ixnode * refNode, ixnode * newNode) {
	newNode->next = refNode->next;
	newNode->prev = refNode;
	
	newNode->next->prev = newNode;
	newNode->prev->next = newNode;
}

void ixlist_insertBefore(ixnode * refNode, ixnode * newNode) {
	newNode->next = refNode;
	newNode->prev = refNode->prev;
	
	newNode->next->prev = newNode;
	newNode->prev->next = newNode;
}

void ixlist_remove(ixnode * node) {
	node->next->prev = node->prev;
	node->prev->next = node->next;
}
