#include <string>
#include "list.h"


bool check_breckets(std::string);

template <class T>
bool hare_and_turtle(const List<T>& list) {
	typename List<T>::Node<T>* hare = list.head();
	typename List<T>::Node<T>* turtle = list.head();

	while (hare != nullptr && hare->next != nullptr) {
		hare = hare->next->next;;
		turtle = turtle->next;

		if (hare == turtle) {
			return true;
		}
	}

	return false;
}


template <class T>
bool CycleReversal(List<T>& list) {
	if (list.head() == nullptr || list.head()->next == nullptr) {
		return false;
	}

	typename List<T>::Node<T>* current = list.head();
	typename List<T>::Node<T>* prev = nullptr;
	typename List<T>::Node<T>* next = nullptr;
	typename List<T>::Node<T>* list_head = list.head();
	bool found_cycle = false;

	while (current != nullptr) {
		next = current->next;
		current->next = prev;

		if (next == list_head) {
			/*found_cycle = true;

			prev = current;
			current = next;
			break;*/
			found_cycle = true;
			break;

		}

		if (next != nullptr && next->next == current) {
			/*found_cycle = true;

			prev = current;
			current = next;
			break;*/
			found_cycle = true;
			break;
		}

		prev = current;
		current = next;

		if (current == list_head) {
			found_cycle = true;
			break;
		}
	}

	/*typename List<T>::Node<T>* restore_current = prev;
	typename List<T>::Node<T>* restore_prev = nullptr;

	while (prev != nullptr) {
		next = prev->next;
		prev->next = current;
		current = prev;
		prev = next;
	}*/
	
	return found_cycle;
}

template <class T>
typename List<T>::Node<T>* FindBegginingCycle(List<T>& list) {
	typename List<T>::Node<T>* hare = list.head();
	typename List<T>::Node<T>* turtle = list.head();

	while (hare != nullptr && hare->next != nullptr) {
		hare = hare->next->next;;
		turtle = turtle->next;
		
		if (turtle == hare) {
			turtle = list.head();

			while (turtle != hare) {
				turtle = turtle->next;
				hare = hare->next;
			}
			return turtle;
		}
	}
	return nullptr;
}
