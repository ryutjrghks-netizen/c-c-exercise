#include<iostream>
#include<queue>
#include<vector>
#include<string>
#include<cstdio>
#include<stdlib.h>
using namespace std;

class node {
public:
	float freq;
	char alphabet;
	node* lchild; node* rchild;
};

struct compare_node {
	bool operator()(const node* a, const node* b) {
		return a->freq > b->freq;   //   freq가 작은 것이 우선(오름차순)
	}
};

void print_hcode(node* tnode, string hcode) {
	if (tnode->lchild == NULL && tnode->rchild == NULL)
		printf("%c --> %s\n", tnode->alphabet, hcode.c_str());

	if (tnode->lchild != NULL) {
		string ncode = hcode + "0";
		print_hcode(tnode->lchild, ncode);
	}

	if (tnode->rchild != NULL) {
		string ncode = hcode + "1";
		print_hcode(tnode->rchild, ncode);
	}
}

void huffman(int n, float* freq) {
	priority_queue<node *, vector<node*>, compare_node> pq;

	for (int i = 0; i < n; i++) {
		node* tnode = (node*)malloc(sizeof(node));

		tnode->freq = freq[i];
		tnode->alphabet = 'A' + i;
		tnode->lchild = tnode->rchild = NULL;
		pq.push(tnode);
	}

	node* nnode;
	float cost = 0;
	node* tnode1, * tnode2;

	while (pq.size() > 1) {
		tnode1 = pq.top();		pq.pop();
		tnode2 = pq.top();		pq.pop();
		nnode = (node*)malloc(sizeof(node));
		nnode->freq = tnode1->freq + tnode2->freq;
		nnode->alphabet = '0';
		cost += nnode->freq;
		nnode->lchild = tnode1;
		nnode->rchild = tnode2;
		pq.push(nnode);
	}

	printf("%f\n", cost);
	nnode = pq.top();

	string hcode;
	print_hcode(nnode, hcode);
}

int main() {
	int n;
	cout << "문자의 개수를 입력하세요: ";
	cin >> n;

	float* freq = new float[n];
	cout << "각 문자의 빈도를 입력하세요:\n";
	for (int i = 0; i < n; i++) {
		cout << "freq[" << i << "] = ";
		cin >> freq[i];
	}

	huffman(n, freq);

	delete[] freq;
	return 0;
}
