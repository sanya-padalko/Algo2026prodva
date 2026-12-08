#include <iostream>
#include <numeric>
#include <vector>

struct Edge {
	size_t u, v;
	size_t l, r;
	size_t w;

	Edge() {
		u = v = l = r = 0;
		w = 1;
	}

	Edge(size_t u_, size_t v_, size_t w_ = 1) : u(u_), v(v_), w(w_) {
		l = r = 0;
	}
};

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

	size_t GetCompCount() {
		std::vector<char> used(parent.size());
		for (size_t i = 0; i != parent.size(); ++i) {
			used[GetParent(i)] = 1;
		}

		size_t compCount = 0;
		for (size_t i = 0; i != parent.size(); ++i) {
			compCount += used[i];
		}

		return compCount;
	}
};

struct Graph {
	size_t vertexCount;
	size_t edgeCount;
	std::vector<Edge> edges;
	std::vector<std::vector<std::pair<size_t, size_t>>> gr;
	std::vector<char> isBridge;
	std::vector<size_t> tin, low;
	size_t timer = 0;

	DSU dsuCon2;
	std::vector<char> usedCon2;

	std::vector<char> impVertex;

	Graph() {
		vertexCount = 0;
		edgeCount = 0;
	}

	Graph(size_t n) {
		vertexCount = n;
		edgeCount = 0;
		dsuCon2 = DSU(n);
		gr.resize(n);
		tin.resize(n);
		low.resize(n);
		usedCon2.resize(n);
		impVertex.resize(n);
	}

	size_t AddEdge(Edge edge) {
		size_t edgeInd = edgeCount;
		edges.push_back(edge);
		gr[edge.u].emplace_back(edge.v, edgeInd);
		gr[edge.v].emplace_back(edge.u, edgeInd);
		++edgeCount;

		return edgeInd;
	}

	void FindBridgesDfs(size_t u, size_t parentEdgeInd) {
		tin[u] = low[u] = ++timer;

		for (auto [v, ind] : gr[u]) {
			if (u == v || parentEdgeInd == ind) {
				continue;
			}

			if (tin[v]) {
				low[u] = std::min(low[u], tin[v]);
			} else {
				FindBridgesDfs(v, ind);
				low[u] = std::min(low[u], low[v]);

				if (low[v] > tin[v]) {
					isBridge[ind] = 1;
				}
			}
		}
	}

	void FindBridges() {
		isBridge.resize(edgeCount);
		for (size_t i = 0; i != vertexCount; ++i) {
			tin[i] = low[i] = 0;
		}
		for (size_t j = 0; j != edgeCount; ++j) {
			isBridge[j] = false;
		}

		timer = 0;
		for (size_t i = 0; i != vertexCount; ++i) {
			if (!tin[i]) {
				FindBridgesDfs(i, edgeCount);
			}
		}
	}

	void FindComponentsCon2(size_t u, size_t commonVertex) {
		usedCon2[u] = 1;

		dsuCon2.Unite(u, commonVertex);
		
		for (auto [v, ind] : gr[u]) {
			if (!usedCon2[v] && !isBridge[ind]) {
				FindComponentsCon2(v, commonVertex);
			}
		}
	}

	void CompressComponentsCon2() {
		FindBridges();

		for (size_t i = 0; i != vertexCount; ++i) {
			usedCon2[i] = 0;
		}

		for (size_t i = 0; i != vertexCount; ++i) {
			if (!usedCon2[i]) {
				FindComponentsCon2(i, i);
			}
		}
	}

	Graph GetCompressedGraph() {						// old graph crashed
		std::vector<int> compInd(vertexCount, -1);
		std::vector<size_t> newVertex(vertexCount);
		int newVertexCount = 0;

		for (size_t i = 0; i != vertexCount; ++i) {
			size_t dsuParent = dsuCon2.GetParent(i);

			if (compInd[dsuParent] == -1) {
				compInd[dsuParent] = newVertexCount++;
			}

			newVertex[i] = compInd[dsuParent];
		}

		Graph newGraph = Graph(newVertexCount);
		for (size_t i = 0; i != edgeCount; ++i) {
			if (!isBridge[i]) {
				continue;
			}

			Edge currentEdge = edges[i];
			currentEdge.u = newVertex[currentEdge.u];
			currentEdge.v = newVertex[currentEdge.v];

			newGraph.AddEdge(currentEdge);
		}

		return newGraph;
	}

};

int main() {
	
}