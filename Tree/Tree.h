#ifndef TREE_H
#define TREE_H

#include <stddef.h>

typedef struct node Node;

namespace std {
	template <typename First, typename Second>
	class pair;
}


class Tree
{
	typedef struct node {
		struct node* m_rightNode{nullptr};
		struct node* m_leftNode{nullptr};
		char nodeValue{0};
	} Node;

public:
	explicit Tree();
	virtual ~Tree();

	inline bool isEmpty() const { return m_isEmpty; }

	void addItem(char item);
	bool contains(char item);

	std::pair<Node*, Node*> findItem(char item);

private:
	void addNode(Node* newNode, Node* rootNode);
	Node* makeNode(char item);
	void clear();

	Node* m_rootNode{nullptr};

	size_t m_size{0};
	bool m_isEmpty{true};
};




#endif
