#include <gtest/gtest.h>
#include "algorithms.h"
#include <string>


//TEST(TestAlgorithms, CheckBreckets) {
//	std::string b1 = { "" };
//	EXPECT_TRUE(check_breckets(b1));
//}
//
//TEST(TestAlgorithms, CB2) {
//	std::string b2 = { "()" };
//	EXPECT_TRUE(check_breckets(b2));
//}
//
//TEST(TestAlgorithms, CB3) {
//	std::string b3 = { "([{}])" };
//	EXPECT_TRUE(check_breckets(b3));
//}
//
//TEST(TestAlgorithms, CB4) {
//	std::string b4 = { "{[](){({})}}" };
//	EXPECT_TRUE(check_breckets(b4));
//}
//
//TEST(TestAlgorithms, CB5) {
//	std::string b5 = { "(" };
//	EXPECT_FALSE(check_breckets(b5));
//}
//
//TEST(TestAlgorithms, CB6) {
//	std::string b6 = { "{[}" };
//	EXPECT_FALSE(check_breckets(b6));
//}
//
//TEST(TestAlgorithms, CB7) {
//	std::string b7 = { ")" };
//	EXPECT_FALSE(check_breckets(b7));
//}

TEST(TestFidnCircle, HareTurtle) {
	List<int> list;

	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.push_back(4);
	list.push_back(5);
	list.push_back(6);

	EXPECT_FALSE(hare_and_turtle(list));

	List<int> list2(list);
	typename List<int>::Node<int>* tail = list2.tail();
	typename List<int>::Node<int>* tmp = list2.head()->next->next;

	tail->next = tmp;

	EXPECT_TRUE(hare_and_turtle(list2));

	tail->next = nullptr;

}

TEST(FindCircle, TwoElements) {
	List<int> list;
	list.push_back(1);
	list.push_back(2);

	typename List<int>::Node<int>* tail = list.tail();
	typename List<int>::Node<int>* tmp = list.head();
	tail->next = tmp;

	EXPECT_TRUE(hare_and_turtle(list));

	tail->next = nullptr;

}

TEST(FindCircle, ReverseCycle) {
	List<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.push_back(4);
	list.push_back(5);
	list.push_back(6);

	typename List<int>::Node<int>* tail = list.tail();
	typename List<int>::Node<int>* tmp = list.head()->next->next;

	tail->next = tmp;
	EXPECT_TRUE(CycleReversal(list));

	tail->next = nullptr;



	List<int> small_list;
	small_list.push_back(1);
	small_list.push_back(2);
	small_list.push_back(3);
	small_list.tail()->next = small_list.head();
	EXPECT_TRUE(CycleReversal(small_list));
	small_list.tail()->next = nullptr;

}

TEST(FindCircle, CycleFromMid) {
	List<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.push_back(4);
	list.push_back(5);
	list.push_back(6);
	list.push_back(7);
	list.push_back(8);
	list.push_back(9);
	list.push_back(10);



	typename List<int>::Node<int>* cycle = list.head()->next->next->next->next->next->next->next;
	typename List<int>::Node<int>*tmp = list.head()->next->next->next->next;
	cycle->next = tmp;

	EXPECT_TRUE(CycleReversal(list));

	cycle->next = nullptr;
}

TEST(FindBeginningCycle, SimpleCycleToHead) {
	List<int> list;
	list.push_back(1);
	list.push_back(2);
	list.push_back(3);

	typename List<int>::Node<int>* tail = list.tail();
	tail->next = list.head();

	typename List<int>::Node<int>* cycle_start = FindBegginingCycle(list);


	EXPECT_EQ(cycle_start->value, 1);

	tail->next = nullptr;

}

TEST(FindBeginningCycle, CycleInMiddle) {
	List<int> list;
	for (int i = 1; i <= 5; i++) {
		list.push_back(i);
	}

	
	typename List<int>::Node<int>* tail = list.tail();           
	typename List<int>::Node<int>* third = list.head()->next->next; 
	tail->next = third;

	typename List<int>::Node<int>* cycle_start = FindBegginingCycle(list);

	EXPECT_EQ(cycle_start->value, 3);
	
	tail->next = nullptr;
}