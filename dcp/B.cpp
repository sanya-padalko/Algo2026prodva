#include <iostream>
#include <vector>
#include <numeric>

struct DSU {
	std::vector<size_t> parent;
	std::vector<size_t> size;

	DSU() {}

	DSU(size_t n) {
		parent.resize(n);
		std::iota(parent.begin(), parent.end(), 0);
		size.resize(n, 1);
	}

	size_t GetParent(size_t u) {
		if (parent[u] == u) {
			return u;
		}

		return parent[u] = GetParent(parent[u]);
	}

	bool Linked(size_t u, size_t v) {
		return GetParent(u) == GetParent(v);
	}

	void Unite(size_t u, size_t v) {
		if (Linked(u, v)) {
			return;
		}

		u = GetParent(u);
		v = GetParent(v);

		if (size[u] < size[v]) {
			parent[u] = v;
			size[v] += size[u];
		}
		else {
			parent[v] = u;
			size[u] += size[v];
		}
	}
};

DSU dsuCon;
DSU dsuCon2;
size_t bridgesCount = 0;
std::vector<size_t> compGraph;


void MakeRoot(size_t u) {
	u = dsuCon2.GetParent(u);
	size_t prev = u;
	size_t cur = u;

	while (true) {
		size_t next = dsuCon2.GetParent(compGraph[cur]);
		compGraph[cur] = prev;

		if (next == cur) {
			break;
		}

		prev = cur;
		cur = next;
	}
}

void OutComponent(size_t u, size_t v)  {
	++bridgesCount;

	size_t pu = dsuCon.GetParent(u);
	size_t pv = dsuCon.GetParent(v);

	if (dsuCon.size[pu] > dsuCon.size[pv]) {
		std::swap(u, v);
	}

	MakeRoot(u);
	compGraph[dsuCon2.GetParent(u)] = dsuCon2.GetParent(v);

	dsuCon.Unite(u, v);
}

std::vector<size_t> used;
size_t GetLca(size_t u, size_t v) {
	static size_t lca_number = 1;
	lca_number += 2;
	
	while (used[u] != lca_number && used[v] != lca_number + 1) {
		if (u == v) {
			return u;
		}

		used[u] = lca_number + 1;
		used[v] = lca_number;

		u = dsuCon2.GetParent(compGraph[u]);
		v = dsuCon2.GetParent(compGraph[v]);
	}

	
	if (used[u] == lca_number) {
		return u;
	}

	return v;
}

void CompressPath(size_t u, size_t lca) {
	while (u != lca) {
		size_t nextNode = compGraph[u];

		dsuCon2.parent[u] = lca;
		dsuCon2.size[lca] += dsuCon2.size[u];
		dsuCon2.parent[lca] = lca;
		// dsuCon2.Unite(u, lca);
		// lca = dsuCon2.GetParent(lca);

		--bridgesCount;
		u = dsuCon2.GetParent(nextNode);
	}
}

void InComponent(size_t u, size_t v) {
	u = dsuCon2.GetParent(u);
	v = dsuCon2.GetParent(v);

	size_t lca = GetLca(u, v);

	CompressPath(u, lca);
	CompressPath(v, lca);
}

void Link(size_t u, size_t v) {
	if (!dsuCon.Linked(u, v)) {
		OutComponent(u, v);
	} else {
		InComponent(u, v);
	}
}

int main() {
	// freopen("bridges.in", "r", stdin);
	// freopen("bridges.out", "w", stdout);
	
	size_t vertexCount = 0, edgeCount = 0;
	std::cin >> vertexCount >> edgeCount;

	dsuCon = DSU(vertexCount);
	dsuCon2 = DSU(vertexCount);
	compGraph.resize(vertexCount);
	std::iota(compGraph.begin(), compGraph.end(), 0);
	used.resize(vertexCount);

	for (size_t i = 0; i != edgeCount; ++i) {
		size_t u, v;
		std::cin >> u >> v;

		--u;
		--v;

		Link(u, v);
	}

	size_t addEdgeCount = 0;
	std::cin >> addEdgeCount;
	for (size_t i = 0; i != addEdgeCount; ++i) {
		size_t u, v;
		std::cin >> u >> v;

		--u;
		--v;

		Link(u, v);
		std::cout << bridgesCount << '\n';
	}
}