// BTRed.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#pragma once
#include <Windows.h>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>
#include <ctime>


#pragma execution_character_set("utf-8")
using namespace std;

template <typename T> class Node {
public:
	Node* parent{};
	Node* right{};
	Node* left{};

	T data{};

	int key{};
	bool isRed{ true };

	explicit Node(T data)
		: data(data) {}
};
template <typename T>
class DynamicArray
{
	T* array{};
	size_t size{};
	size_t capacity{};

	void overwrite_array()
	{
		T* temp_array = new T[capacity];

		for (size_t i = 0; i < size; i++)
			temp_array[i] = array[i];

		delete[] array;
		array = temp_array;
	}

public:
	DynamicArray()
		: size(0), capacity(1)
	{
		array = new T[capacity];
	}
	~DynamicArray()
	{
		clear();
		delete[] array;
	}

	size_t get_size() const { return size; }
	size_t get_capacity() const { return capacity; }

	void append(T value)
	{
		if (size == capacity) extend_array();
		array[size] = value;
		size++;
	}

	void pop()
	{
		if (size == 0) throw out_of_range("Pop from empty list.");

		delete array[size - 1];
		array[size - 1] = nullptr;
		size--;

		if (size == capacity / 2) shrink_array();
	}

	void extend_array()
	{
		capacity *= 2;
		overwrite_array();
	}

	void shrink_array()
	{
		capacity = size;
		overwrite_array();
	}

	T& operator[](size_t index)
	{
		if (index >= size)
			throw out_of_range("Index out of range.");

		return array[index];
	}

	void clear()
	{
		while (size > 0)
			pop();
	}

	void bubble_sort(int (*cmp)(T, T))
	{
		bool swapped;
		for (size_t i = 0; i < size - 1; i++)
		{
			swapped = false;
			for (size_t j = 0; j < size - i - 1; j++)
			{
				int cmp_result = cmp(array[j], array[j + 1]);
				if (cmp_result == 1)
				{
					swap(array[j], array[j + 1]);
					swapped = true;
				}
			}
		}
	}

	string to_string(string(*get_elem_data)(T))
	{
		ostringstream array_string;
		array_string
			<< left << setw(25)
			<< "List size" << setw(22) << size << "\n" << setw(25)
			<< "List capacity" << setw(22) << capacity << "\n" << setw(25)
			<< "List address" << setw(22) << this << "\n";

		if (size == 0)
			return array_string.str();

		for (size_t i = 0; i < min(size, 5); i++)
			array_string << setw(26) << (string("\nElement [") + std::to_string(i) + ']') << setw(22) << get_elem_data(array[i]);

		if (size <= 5)
		{
			return array_string.str();
		}

		for (size_t i = size - 5; i < size; i++)
			array_string << setw(26) << (string("\nElement [") + std::to_string(i) + ']')<< setw(22) << get_elem_data(array[i]);
		return array_string.str();
	}
};
template <typename T> class RedBlackTree {
private:
	Node<T>* root_{};
	int size_{};
	void insert_node(T data)
	{
		Node<T>* node = new_node(data, true);
		if (root_ == nullptr) {
			root_ = node;
			node->isRed = false;
			return;
		}
		Node<T>* current = root_;
		Node<T>* parent = nullptr;

		while (current) {
			parent = current;
			if (*node->data < *current->data)
				current = current->left;
			else
				current = current->right;
		}
		node->parent = parent;

		if (*node->data < *parent->data)
			parent->left = node;
		else
			parent->right = node;

		insertion_fix(node);
	}

	void insertion_fix(Node<T>* node)
	{
		Node<T>* uncle = nullptr;
		while (node->parent->isRed == true)
		{
			if (node->parent == node->parent->parent->left)
			{
				uncle = node->parent->parent->right;
				if (uncle && uncle->isRed == true)
				{
					uncle->isRed = false;
					node->parent->isRed = false;
					node->parent->parent->isRed = true;
					node = node->parent->parent;
				}
				else {
					if (node == node->parent->right)
					{
						node = node->parent;
						left_rotate(node);
					}
					node->parent->isRed = false;
					node->parent->parent->isRed = true;
					right_rotate(node->parent->parent);
				}
			}
			else if (node->parent == node->parent->parent->right)
			{
				uncle = node->parent->parent->left;
				if (uncle && uncle->isRed == true)
				{
					uncle->isRed = false;
					node->parent->isRed = false;
					node->parent->parent->isRed = true;
					node = node->parent->parent;
				}
				else {
					if (node == node->parent->left)
					{
						node = node->parent;
						right_rotate(node);
					}
					node->parent->isRed = false;
					node->parent->parent->isRed = true;
					left_rotate(node->parent->parent);
				}
			}
			if (node == root_)
				break;
		}
		root_->isRed = false;
	}

	void left_rotate(Node<T>* p)
	{
		Node<T>* rc = p->right;
		p->right = rc->left;

		if (rc->left != nullptr)
			rc->left->parent = p;

		rc->parent = p->parent;

		if (p->parent == nullptr)
			root_ = rc;
		else if (p == p->parent->left)
			p->parent->left = rc;
		else
			p->parent->right = rc;

		rc->left = p;
		p->parent = rc;
	}

	void right_rotate(Node<T>* p)
	{
		Node<T>* lc = p->left;
		p->left = lc->right;

		if (lc->right != nullptr)
			lc->right->parent = p;

		lc->parent = p->parent;

		if (p->parent == nullptr)
			root_ = lc;
		else if (p == p->parent->right)
			p->parent->right = lc;
		else
			p->parent->left = lc;

		lc->right = p;
		p->parent = lc;
	}

	Node<T>* new_node(T data, bool isRed)
	{
		Node<T>* new_node = new Node<T>(data);
		size_++;

		new_node->isRed = isRed;
		new_node->key = size_;

		return new_node;
	}
	Node<T>* find(T data, Node<T>* root)
	{
		if (root == nullptr || *data == *root->data)
			return root;

		if (*data > *root->data)
			return find(data, root->right);
		return find(data, root->left);
	}

	int get_depth(Node<T>* root)
	{
		if (!root) return 0;

		const int left_depth = get_depth(root->left);
		const int right_depth = get_depth(root->right);

		const int depth = 1 + max(left_depth, right_depth);

		return depth;
	}

	void pre_order_traversal(Node<T>* root, DynamicArray<Node<T>*>& array)
	{
		if (!root) return;

		array.append(root);
		pre_order_traversal(root->left, array);
		pre_order_traversal(root->right, array);
	}

	void in_order_traversal(Node<T>* root, DynamicArray<Node<T>*>& array)
	{
		if (!root) return;

		in_order_traversal(root->left, array);
		array.append(root);
		in_order_traversal(root->right, array);
	}

	void delete_node(Node<T>*& root)
	{
		if (!root)
			return;

		delete_node(root->left);
		delete_node(root->right);

		size_--;
		delete root;
		root = nullptr;
	}

public:

	void insert(T data)
	{
		insert_node(data);
	}

	Node<T>* find(T data)
	{
		return find(data, root_);
	}

	int get_depth()
	{
		return get_depth(root_);
	}

	void in_order_traversal(DynamicArray<Node<T>*>& array)
	{
		in_order_traversal(root_, array);
	}

	void pre_order_traversal(DynamicArray<Node<T>*>& array)
	{
		pre_order_traversal(root_, array);
	}

	string to_string(const int nodes_amount = 0)
	{
		ostringstream array_string;
		const int depth = get_depth();
		array_string
			<< left << setw(25) << "Tree size"
			<< setw(22) << size_ << "\n"
			<< setw(25) << "Tree depth"
			<< setw(22) << depth << "\n"
			<< setw(25) << "Tree log"
			<< setw(22) << depth / log2(size_ + 1) << "\n";


		if (size_ == 0) return array_string.str();

		const int max_index = nodes_amount == 0 ? min(size_, 10) : min(size_, nodes_amount);

		auto* pre_order_array = new DynamicArray<Node<T>*>();
		pre_order_traversal(*pre_order_array);

		array_string << "{\n";
		for (int i = 0; i < max_index; i++) {
			Node<T>* node = pre_order_array->operator[](i);

			string parent_node = (node->parent == nullptr) ? "NULL" : (std::to_string(node->parent->key));
			string left_node = (node->left == nullptr) ? "NULL" : (std::to_string(node->left->key));
			string right_node = (node->right == nullptr) ? "NULL" : (std::to_string(node->right->key));
			string color = (node->isRed == true) ? "red" : "black";

			array_string << "\t(" << node->key << ": "
				<< "[" << color << ", p: " << parent_node << ", l: " << left_node
				<< ", r: " << right_node
				<< "], data: " << *node->data << "),\n";
		}
		array_string << "}\n";

		for (size_t i = 0; i < pre_order_array->get_size(); i++)
			pre_order_array->operator[](i) = nullptr;

		delete pre_order_array;

		return array_string.str();
	}

	void clear()
	{
		delete_node(root_);
	}
};
int my_rand(const int rand_num) {
	int x = rand();
	x <<= 15;
	x ^= rand();
	x %= rand_num + 1;
	return x;
}
int main()
{
	srand(time(NULL));
	SetConsoleOutputCP(65001);

	constexpr int MAX_ORDER = 7;
	auto* rbt = new RedBlackTree< int* >();

	for (int o = 1; o <= MAX_ORDER; o++) {
		const int n = pow(10, o);

		clock_t t1 = clock();
		for (int i = 0; i < n; i++)
		{
			int* num = new int(my_rand(n * 2));
			rbt->insert(num);
		}
		clock_t t2 = clock();

		const double exec_time = (t2 - t1) / static_cast<double>(CLOCKS_PER_SEC) * 1000;
		cout
			<< rbt->to_string()
			<< "Exec. Time: " << exec_time << " ms" << endl;


		const int m = pow(10, 4);
		int hits = 0;
		t1 = clock();
		for (int i = 0; i < m; i++)
		{
			int* num = new int(my_rand(n * 2));
			auto* result = rbt->find(num);
			if (result != NULL)
				hits++;
			delete num;
		}
		t2 = clock();

		const double finding_time = (t2 - t1) / static_cast<double>(CLOCKS_PER_SEC) * 1000;
		cout
			<< "Hits: " << hits
			<< "\nFinding Time: " << finding_time << " ms" << endl;

		rbt->clear();
		cout << "Tree is cleared.\n" << endl;
	}
	delete rbt;
	return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
