#include <iostream>
#include <vector>
#include <numeric>

std::vector<size_t> changeInd;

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

		changeInd.push_back(u);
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

		changeInd.push_back(u);
		changeInd.push_back(v);
	}
};

DSU dsuCon2;
size_t bridgesCount = 0;
std::vector<size_t> compGraph;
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

		changeInd.push_back(u);
		changeInd.push_back(v);

		u = dsuCon2.GetParent(compGraph[u]);
		v = dsuCon2.GetParent(compGraph[v]);
	}

	
	if (used[u] == lca_number) {
		return u;
	}

	return v;
}

void CompressPath(size_t u, size_t lca) {
	changeInd.push_back(lca);

	while (u != lca) {
		size_t nextNode = compGraph[u];

		dsuCon2.parent[u] = lca;
		dsuCon2.size[lca] += dsuCon2.size[u];
		dsuCon2.parent[lca] = lca;
		// dsuCon2.Unite(u, lca);
		// lca = dsuCon2.GetParent(lca);

		changeInd.push_back(u);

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
	InComponent(u, v);
}

int main() {
	// freopen("bridges2.in", "r", stdin);
	// freopen("bridges2.out", "w", stdout);
	
	size_t vertexCount = 0, queryCount = 0;
	std::cin >> vertexCount >> queryCount;

	used.resize(vertexCount);
	dsuCon2 = DSU(vertexCount);
	compGraph.resize(vertexCount);

	compGraph[0] = 0;
	for (size_t i = 1; i != vertexCount; ++i) {
		std::cin >> compGraph[i];
		--compGraph[i];
	}

	bridgesCount = vertexCount - 1;
	size_t lastBridgesCount = bridgesCount;
	std::vector<size_t> lastCompGraph(vertexCount);
	std::vector<size_t> lastParent(vertexCount);
	std::vector<size_t> lastSize(vertexCount);
	for (size_t i = 0; i != vertexCount; ++i) {
		lastCompGraph[i] = compGraph[i];
		lastParent[i] = dsuCon2.parent[i];
		lastSize[i] = dsuCon2.size[i];
	}

	changeInd.reserve(10 * vertexCount);
	for (size_t i = 0; i != queryCount; ++i) {
		size_t changeCount = 0;
		std::cin >> changeCount;
		
		for (size_t j = 0; j != changeCount; ++j) {
			size_t u, v;
			std::cin >> u >> v;
			
			--u;
			--v;

			Link(u, v);
		}

		std::cout << bridgesCount << '\n';

		bridgesCount = lastBridgesCount;
		for (size_t ind : changeInd) {
			dsuCon2.parent[ind] = lastParent[ind];
			dsuCon2.size[ind] = lastSize[ind];
			compGraph[ind] = lastCompGraph[ind];
		}
		changeInd.clear();
	}
}