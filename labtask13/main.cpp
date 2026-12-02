#include<iostream>

using namespace std;


template <typename T>
class BST {
	template <typename U>    // if we take same type variable in nested scope it works in windows but it will not work in linux, so safe side keep it diff.
	struct node {
		U val;
		node <U> * left, * right, * parent;

	};
	node <T>* Head;   // sentinel: Head->parent = root, Head->left = min, Head->right = max
	                  // an empty child pointer always points to Head (Head works as "null")

	// smallest node in the subtree starting at ptr
	node <T>* leftMost(node <T>* ptr)
	{
		while (ptr->left != Head)
			ptr = ptr->left;
		return ptr;
	}

	// largest node in the subtree starting at ptr
	node <T>* rightMost(node <T>* ptr)
	{
		while (ptr->right != Head)
			ptr = ptr->right;
		return ptr;
	}

	void destroy(node <T>* ptr)
	{
		if (ptr == Head)
			return;
		destroy(ptr->left);
		destroy(ptr->right);
		delete ptr;
	}

public:

	class iterator {
		node <T>* it;
		node <T>* Head;
		friend class BST;

		iterator(node <T>* p, node <T>* h)
		{
			it = p;
			Head = h;
		}

	public:
		iterator()
		{
			it = nullptr;
			Head = nullptr;
		}

		T& operator*()
		{
			return it->val;
		}

		// in-order successor (next bigger value)
		iterator& operator++()
		{
			if (it == Head)              // ++end() stays at end()
				return *this;
			if (it->right != Head) {     // go right once, then fully left
				it = it->right;
				while (it->left != Head)
					it = it->left;
			}
			else {                       // go up until we come from a left child
				node <T>* p = it->parent;
				while (p != Head && it == p->right) {
					it = p;
					p = p->parent;
				}
				it = p;
			}
			return *this;
		}

		iterator operator++(int)
		{
			iterator old = *this;
			++(*this);
			return old;
		}

		// in-order predecessor (next smaller value)
		iterator& operator--()
		{
			if (it == Head) {            // --end() gives the max
				it = Head->right;
				return *this;
			}
			if (it->left != Head) {
				it = it->left;
				while (it->right != Head)
					it = it->right;
			}
			else {
				node <T>* p = it->parent;
				while (p != Head && it == p->left) {
					it = p;
					p = p->parent;
				}
				it = p;
			}
			return *this;
		}

		iterator operator--(int)
		{
			iterator old = *this;
			--(*this);
			return old;
		}

		bool operator==(const iterator& other) const
		{
			return it == other.it;
		}

		bool operator!=(const iterator& other) const
		{
			return it != other.it;
		}
	};

	BST()
	{
		Head = new node<T>;
		Head->parent = Head;
		Head->left = Head;
		Head->right = Head;

	}

	~BST()
	{
		destroy(Head->parent);
		delete Head;
	}

	iterator begin()
	{
		return iterator(Head->left, Head);    // min element (Head itself if tree is empty)
	}

	iterator end()
	{
		return iterator(Head, Head);
	}

	void insert(const T &v)
	
	{
		if (empty()) {

			node <T>* root;
			root = new node<T>;
			root->val = v;
			root->parent = Head;
			root->left = Head;
			root->right = Head;
			Head->parent = root;
			Head->left = root;
			Head->right = root;
			return;
		}

		node <T>* temp;
		temp = new node<T>;
		temp->val = v;
		temp->left = Head;
		temp->right = Head;
		node<T>* ptr;
		ptr = Head->parent;    // start from root

		while (1)
		{
			if (temp->val < ptr->val) {
				if (ptr->left == Head) {

					ptr->left = temp;
					temp->parent = ptr;
					if (ptr == Head->left)     // ptr was the min, now temp is the min
						Head->left = temp;
					return;

				}
				else {
					ptr = ptr->left;
				}

			}
			else {

				if (ptr->right == Head) {

					ptr->right = temp;
					temp->parent = ptr;
					if (ptr == Head->right)    // ptr was the max, now temp is the max
						Head->right = temp;
					return;

				}
				else {

					ptr = ptr->right;
				}
			}
		}

	}
	// contains functions check value exist if yes return true or false

	bool contains(const T v)
	{
		return find(v) != end();
	}

	// find returns iterator to value, or end() if not found
	iterator find(const T v)
	{
		node<T>* ptr;

		ptr = Head->parent;
		while (ptr != Head) {
			if (v == ptr->val)
				return iterator(ptr, Head);
			else if (v < ptr->val)
				ptr = ptr->left;
			else
				ptr = ptr->right;
		}
		return end();
	}

	bool empty()
	{

		return (Head->parent == Head);

	}

	// Erase func, return iterator of next / following pointer of erased element.
	iterator erase(iterator pos)
	{
		if (pos.it == Head || pos.it == nullptr)   // nothing to erase
			return end();

		node <T>* ptr;
		ptr = pos.it;
		iterator next = pos;
		next++;                                     // remember the next element before deleting

		// Case 3: two children -> copy successor's value here, then delete the successor node
		if (ptr->left != Head && ptr->right != Head)
		{
			node <T>* succ = leftMost(ptr->right);  // smallest value on the right side
			ptr->val = succ->val;
			next = iterator(ptr, Head);             // ptr now holds the next value
			ptr = succ;                             // succ has no left child, so it is case 1 or 2
		}

		// Now ptr has 0 or 1 child
		node <T>* child;
		if (ptr->left != Head)
			child = ptr->left;
		else
			child = ptr->right;                     // may be Head (no child = leaf)

		if (child != Head)
			child->parent = ptr->parent;

		// link parent to child
		if (ptr->parent == Head)                    // ptr is the root
			Head->parent = child;
		else if (ptr->parent->left == ptr)
			ptr->parent->left = child;
		else
			ptr->parent->right = child;

		// fix min and max in Head
		if (Head->left == ptr) {
			if (child != Head)
				Head->left = leftMost(child);
			else
				Head->left = ptr->parent;           // Head if tree became empty
		}
		if (Head->right == ptr) {
			if (child != Head)
				Head->right = rightMost(child);
			else
				Head->right = ptr->parent;
		}

		delete ptr;
		return next;
	}

	void print()
	{
		for (iterator i = begin(); i != end(); i++)
			cout << *i << " ";
		cout << endl;
	}

};


int main()
{
	BST<int> tree;
	cout << "Empty at start: " << tree.empty() << endl;

	int values[] = { 50, 30, 70, 20, 40, 60, 80, 35, 45, 65 };
	for (int v : values)
		tree.insert(v);

	cout << "In-order: ";
	tree.print();
	cout << "Min: " << *tree.begin() << "  Max: " << *(--tree.end()) << endl;
	cout << "contains 40: " << tree.contains(40) << "  contains 99: " << tree.contains(99) << endl;

	BST<int>::iterator it;

	it = tree.erase(tree.find(20));   // leaf
	cout << "Erase 20 (leaf), next = " << *it << " -> ";
	tree.print();

	it = tree.erase(tree.find(60));   // only right child
	cout << "Erase 60 (one child), next = " << *it << " -> ";
	tree.print();

	it = tree.erase(tree.find(30));   // two children
	cout << "Erase 30 (two children), next = " << *it << " -> ";
	tree.print();

	it = tree.erase(tree.find(50));   // root with two children
	cout << "Erase 50 (root), next = " << *it << " -> ";
	tree.print();

	it = tree.erase(tree.find(80));   // max
	cout << "Erase 80 (max), next is end: " << (it == tree.end()) << " -> ";
	tree.print();
	cout << "New max: " << *(--tree.end()) << endl;

	// erase everything using the returned iterator
	it = tree.begin();
	while (it != tree.end())
		it = tree.erase(it);
	cout << "Empty after erasing all: " << tree.empty() << endl;

	return 0;
}
