#ifndef TREE_H
#define TREE_H

#include <stddef.h>


class Tree
{
public:
	explicit Tree();
	virtual ~Tree();

	inline bool isEmpty() const { return m_isEmpty; }

	void addItem(char item);
	bool contains(char item);
	void findItem(char item);



private:

	typedef struct node {
		struct node* m_rightNode{nullptr};
		struct node* m_leftNode{nullptr};
		char nodeValue{0};
	} Node;

	void addNode(Node* newNode, Node* rootNode);
	Node* makeNode(char item);
	void clear();


//	Node* m_rightNode{nullptr};
//	Node* m_leftNode{nullptr};

	Node* m_rootNode{nullptr};

	size_t m_size{0};
	bool m_isEmpty{true};
};




#endif
