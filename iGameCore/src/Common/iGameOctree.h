/**
 * @class   iGameOctree
 * @brief   
 *
 */
#ifndef iGameOctree_h
#define iGameOctree_h

#include "iGameBox3.h"

IGAME_NAMESPACE_BEGIN

template <class ScalarT>
class iGameOctree {
protected:
	class Node;
public:
	typedef ScalarT Scalar;
	typedef Node NodeType;
	typedef NodeType* NodePointer;
	typedef Box3<ScalarT> VoxelType;
	typedef VectorD<ScalarT,3> VectorType;
	typedef VoxelType* VoxelPointer;
protected:
	class Node {
	public:
		Node()
		{
			parent = nullptr;
			level = -1;
		}
		Node(NodePointer parent, int level)
		{
			this->parent = parent;
			this->level = level;
			for (int i = 0; i < 8; ++i) {
				sons[i] = nullptr;
			}
		}
		~Node() {}

		inline NodePointer& Son(int sonIndex) {
			assert(0 <= sonIndex && sonIndex <= 8);
			return sons[sonIndex];
		};

	private:
		int id;
		int level;
		NodePointer parent;
		VoxelType voxel;
		NodePointer sons[8];
		bool isLeaf;
		template<class ScalarT>
		friend class iGameOctree;
	};
public:
	void Initialize(VoxelType box, int maxDepth = 0)
	{
		this->boundingBox = box;
		this->maxDepth = maxDepth;
		size = 1 << maxDepth;

		Node* root = new Node(nullptr, 0);
		root->id = 0;
		nodes.clear();
		nodes.push_back(root);
		root->voxel = box;
		root->isLeaf = true;
	};

	inline VoxelType BoundingBox() { return boundingBox; }
	inline int Size() { return size; }
	inline int MaxDepth() { return maxDepth; }
	inline int NodeCount() const { return int(nodes.size()); }

	inline NodePointer Root() const { return nodes[0]; }
	inline NodePointer GetNode(int idx) const { return nodes[idx]; }
	inline int Idx(const NodePointer n) const { return n->id; }
	inline VoxelType Voxel(const NodePointer n) { return n->voxel; }
	inline int Level(const NodePointer n) const { return n->level; }
	inline NodePointer& Son(NodePointer n, int i) const { return n->Son(i); }
	inline NodePointer	Parent(const NodePointer n) const { return n->parent; }
	inline bool IsLeaf(const NodePointer n) const { return n->isLeaf; }
	inline VectorType Center(const NodePointer n) const { return n->voxel.Center(); }
	inline VectorType Min(const NodePointer n) const { return n->voxel.min; }
	inline VectorType Max(const NodePointer n) const { return n->voxel.max; }

	int WhatSon(NodePointer n) const
	{
		if (n == Root())
			assert(false);

		NodePointer parent = Parent(n);
		for (int i = 0; i < 8; ++i)
			if (parent->Son(i) == n)
				return i;

		return -1;
	}

	NodePointer FindNode(const Vector3i& path) {
		assert(path[0] >= 0 && path[0] < size);
		assert(path[1] >= 0 && path[1] < size);
		assert(path[2] >= 0 && path[2] < size);

		NodePointer curNode = Root();
		int rootLevel = 0;
		int shiftLevel = maxDepth - 1;

		while (shiftLevel >= rootLevel) {
			int nextSon = 0;
			if ((path[2] >> shiftLevel) % 2) nextSon += 1;
			if ((path[1] >> shiftLevel) % 2) nextSon += 2;
			if ((path[0] >> shiftLevel) % 2) nextSon += 4;
			NodePointer nextNode = Son(curNode, nextSon);
			if (nextNode != nullptr)
				curNode = nextNode;
			else
				return curNode;
			--shiftLevel;
		}
		return curNode;
	}

	NodePointer NewNode(NodePointer parent, int i)
	{
		int level = Level(parent) + 1;

		Node* node = new Node(parent, level);
		nodes.push_back(node);
		Son(parent, i) = node;
		parent->isLeaf = false;
		node->isLeaf = true;
		node->id = nodes.size() - 1;

		VoxelType& bbox = parent->voxel;
		VectorType center = parent->voxel.Center();
		switch (i) {
		case 0: node->voxel = VoxelType(bbox.min, center); break;                      // 左后下
		case 1: node->voxel = VoxelType(VectorType(bbox.min[0], bbox.min[1], center[2]), // 左后上
			VectorType(center[0], center[1], bbox.max[2])); break;
		case 2: node->voxel = VoxelType(VectorType(bbox.min[0], center[1], bbox.min[2]), // 右后下
			VectorType(center[0], bbox.max[1], center[2])); break;
		case 3: node->voxel = VoxelType(VectorType(bbox.min[0], center[1], center[2]),   // 右后上
			VectorType(center[0], bbox.max[1], bbox.max[2])); break;
		case 4: node->voxel = VoxelType(VectorType(center[0], bbox.min[1], bbox.min[2]), // 左前下
			VectorType(bbox.max[0], center[1], center[2])); break;
		case 5: node->voxel = VoxelType(VectorType(center[0], bbox.min[1], center[2]),   // 左前上
			VectorType(bbox.max[0], center[1], bbox.max[2])); break;
		case 6: node->voxel = VoxelType(VectorType(center[0], center[1], bbox.min[2]),   // 右前下
			VectorType(bbox.max[0], bbox.max[1], center[2])); break;
		case 7: node->voxel = VoxelType(center, bbox.max); break;                      // 右前上
		default: break;
		}
		return node;
	}
	void NewNode(NodePointer parent) {
		assert(parent != nullptr);
		assert(parent->isLeaf == true);
		int level = Level(parent) + 1;
		if (level > maxDepth) {
			maxDepth = level;
			size = 1 << maxDepth;
		}

		for (int i = 0; i < 8; ++i) {
			Node* node = NewNode(parent, i);
		}
	}

	Vector3i Interize(const VectorType& pf) const
	{
		Vector3i pi;

		assert(pf[0] >= boundingBox.min[0] && pf[0] <= boundingBox.max[0]);
		assert(pf[1] >= boundingBox.min[1] && pf[1] <= boundingBox.max[1]);
		assert(pf[2] >= boundingBox.min[2] && pf[2] <= boundingBox.max[2]);

		pi[0] = int((pf[0] - boundingBox.min[0]) * size / (boundingBox.max[0] - boundingBox.min[0]));
		pi[1] = int((pf[1] - boundingBox.min[1]) * size / (boundingBox.max[1] - boundingBox.min[1]));
		pi[2] = int((pf[2] - boundingBox.min[2]) * size / (boundingBox.max[2] - boundingBox.min[2]));

		if (pi[0] >= size) pi[0] = size - 1;
		if (pi[1] >= size) pi[1] = size - 1;
		if (pi[2] >= size) pi[2] = size - 1;
		return pi;
	}
	VectorType DeInterize(const Vector3i& pi) const
	{
		VectorType pf;

		assert(pi[0] >= 0 && pi[0] < size);
		assert(pi[1] >= 0 && pi[1] < size);
		assert(pi[2] >= 0 && pi[2] < size);

		pf[0] = pi[0] * (boundingBox.max[0] - boundingBox.min[0]) / size + boundingBox.min[0];
		pf[1] = pi[1] * (boundingBox.max[1] - boundingBox.min[1]) / size + boundingBox.min[1];
		pf[2] = pi[2] * (boundingBox.max[2] - boundingBox.min[2]) / size + boundingBox.min[2];

		return pf;
	}


private:
	// 2^maxDepth
	int	size;
	int	maxDepth;

	std::vector<Node*> nodes;
	VoxelType boundingBox;
};

typedef iGameOctree<double> Octree;

IGAME_NAMESPACE_END
#endif