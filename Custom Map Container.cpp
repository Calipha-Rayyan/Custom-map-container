// QUESTION 2.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>

template <typename K, typename V>
class Map {
private:
	struct Node {
		K key;
		V value;
		Node* left;
		Node* right;
		Node* parent;

		Node(const K& k, const V& v, Node* p = nullptr) : key(k), value(v), left(nullptr), right(nullptr), parent(p) {}
	};

	Node* root;
	Node* dummy;  // Dummy head node
	size_t node_count;

	// Helper function to delete all nodes
	void clear(Node* node) {
		if (!node) {
			return;
		}
		clear(node->left);
		clear(node->right);
		delete node;
	}

	// Helper function to find a node with a specific key
	Node* find_node(const K& key) const {
		Node* current = root;
		while (current) {
			if (key < current->key) {
				current = current->left;
			}
			else if (key > current->key) {
				current = current->right;
			}
			else {
				return current;
			}
		}
		return nullptr;
	}

	// Transplant one subtree with another
	void transplant(Node* u, Node* v) {
		if (!u->parent) {
			root = v;
		}
		else if (u == u->parent->left) {
			u->parent->left = v;
		}
		else {
			u->parent->right = v;
		}
		if (v) {
			v->parent = u->parent;
		}
	}

	// Find the minimum node in a subtree
	Node* minimum(Node* node) const {
		while (node->left) {
			node = node->left;
		}
		return node;
	}

	// Find the maximum node in a subtree
	Node* maximum(Node* node) const {
		while (node->right) {
			node = node->right;
		}
		return node;
	}

	// Recursive copy helper
	Node* copy_node(Node* node, Node* parent) {
		if (!node) return nullptr;
		Node* new_node = new Node(node->key, node->value, parent);
		new_node->left = copy_node(node->left, new_node);
		new_node->right = copy_node(node->right, new_node);
		return new_node;
	}

public:
	// Constructor
	Map() : root(nullptr), dummy(new Node(K(), V())), node_count(0) {}

	// Destructor
	~Map() {
		clear(root);
		delete dummy;
	}

	// Copy constructor
	Map(const Map& other) : root(nullptr), dummy(new Node(K(), V())), node_count(0) {
		root = copy_node(other.root, nullptr);
		node_count = other.node_count;
	}

	// Assignment operator
	Map& operator=(const Map& other) {
		if (this == &other) {
			return *this;
		}
		clear(root);
		root = copy_node(other.root, nullptr);
		node_count = other.node_count;
		return *this;
	}

	// Insert a key-value pair
	void insert(const K& key, const V& value) {
		Node* parent = nullptr;
		Node* current = root;
		while (current) {
			parent = current;
			if (key < current->key) {
				current = current->left;
			}
			else if (key > current->key) {
				current = current->right;
			}
			else {
				current->value = value; // Update value if key exists
				return;
			}
		}
		Node* new_node = new Node(key, value, parent);
		if (!parent) {
			root = new_node;
		}
		else if (key < parent->key) {
			parent->left = new_node;
		}
		else {
			parent->right = new_node;
			++node_count;
		}
	}

	// Access a value by key
	V& at(const K& key) {
		Node* node = find_node(key);
		if (!node) {
			std::cout << "ERROR: Key not found...\n";
			exit(1);
		}
		return node->value;
	}

	// Operator[] for inserting or accessing
	V& operator[](const K& key) {
		Node* node = find_node(key);
		if (!node) {
			insert(key, V());
			node = find_node(key);
		}
		return node->value;
	}

	// Erase a key-value pair
	void erase(const K& key) {
		Node* node = find_node(key);
		if (!node) {
			return;
		}
		if (!node->left) {
			transplant(node, node->right);
		}
		else if (!node->right) {
			transplant(node, node->left);
		}
		else {
			Node* successor = minimum(node->right);
			if (successor->parent != node) {
				transplant(successor, successor->right);
				successor->right = node->right;
				successor->right->parent = successor;
			}
			transplant(node, successor);
			successor->left = node->left;
			successor->left->parent = successor;
		}
		delete node;
		--node_count;
	}

	// Count occurrences of a key
	size_t count(const K& key) const {
		return find_node(key) ? 1 : 0;
	}

	// Check if a key is in the map
	bool contains(const K& key) const {
		return find_node(key) != nullptr;
	}

	// Size of the map
	size_t size() const {
		return node_count;
	}

	// Check if the map is empty
	bool empty() const {
		return node_count == 0;
	}

	// Clear the map
	void clear() {
		clear(root);
		root = nullptr;
		node_count = 0;
	}

	// Iterator for in-order traversal
	class iterator {
	private:
		Node* current;

	public:
		iterator(Node* start) : current(start) {}

		Node* get_current() const {
			return current;
		}

		iterator& operator++() {
			if (current->right) {
				current = current->right;
				while (current->left) {
					current = current->left;
				}
			}
			else {
				Node* parent = current->parent;
				while (parent && current == parent->right) {
					current = parent;
					parent = parent->parent;
				}
				current = parent;
			}
			return *this;
		}

		bool operator!=(const iterator& other) const {
			return current != other.current;
		}
	};

	class reverse_iterator {
	private:
		Node* current;

	public:
		reverse_iterator(Node* start) : current(start) {}

		Node* get_current() const {
			return current;
		}

		reverse_iterator& operator++() {
			if (current->left) {
				current = current->left;
				while (current->right) {
					current = current->right;
				}
			}
			else {
				Node* parent = current->parent;
				while (parent && current == parent->left) {
					current = parent;
					parent = parent->parent;
				}
				current = parent;
			}
			return *this;
		}

		bool operator!=(const reverse_iterator& other) const {
			return current != other.current;
		}
	};

	iterator begin() {
		return iterator(minimum(root));
	}

	iterator end() {
		return iterator(nullptr);
	}

	reverse_iterator rbegin() {
		return reverse_iterator(maximum(root));
	}

	reverse_iterator rend() {
		return reverse_iterator(nullptr);
	}
};

int main() {
	Map<std::string, int> myMap;

	// Insert elements
	myMap.insert("Rayyan", 10);
	myMap.insert("Haider", 20);
	myMap["Zain"] = 30;

	// Access elements
	std::cout << "Value of 'Haider': " << myMap.at("Haider") << "\n";

	// Iterate through the map in normal order
	std::cout << "Map contents (in-order):\n";
	//Map<std::string, int>::iterator it;
	for (auto it = myMap.begin(); it != myMap.end(); ++it) {
		std::cout << it.get_current()->key << ": " << it.get_current()->value << "\n";
	}

	// Iterate through the map in reverse order
	std::cout << "Map contents (reverse-order):\n";
	//Map<std::string, int>::reverse_iterator rit;
	for (auto rit = myMap.rbegin(); rit != myMap.rend(); ++rit) {
		std::cout << rit.get_current()->key << ": " << rit.get_current()->value << "\n";
	}

	return 0;
}
