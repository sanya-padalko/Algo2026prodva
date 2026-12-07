#include <iostream>
#include <vector>
#include <numeric>

struct DSU {
	std::vector<size_t> parent;
	std::vector<size_t> size;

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

	void RecMakeRoot(size_t u, size_t last) {
		if (parent[u] == u) {
			parent[u] = last;
			return;
		}

		RecMakeRoot(parent[u], u);
		parent[u] = last;
	}

	void MakeRoot(size_t u) {
		RecMakeRoot(u, u);
	}
};

DSU dsuCon;
DSU dsuCon2;
size_t bridgesCount = 0;

void OutComponent(size_t u, size_t v);

void InComponent(size_t u, size_t v);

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