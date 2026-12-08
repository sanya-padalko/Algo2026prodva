#include <iostream>
#include <numeric>
#include <vector>
#include <map>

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
	std::vector<size_t> newVertex;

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
		newVertex.resize(n);
	}

	size_t AddEdge(Edge edge) {
		size_t edgeInd = edgeCount;
		edges.push_back(edge);
		gr[edge.u].emplace_back(edge.v, edgeInd);
		gr[edge.v].emplace_back(edge.u, edgeInd);
		++edgeCount;
		isBridge.push_back(0);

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

				if (low[v] > tin[u]) {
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
		CompressComponentsCon2();

		std::vector<int> compInd(vertexCount, -1);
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

std::vector<char> isImp;
std::vector<char> usedImp;
std::vector<char> deleteEdge;
std::array<size_t, 3> ImpVertexDfs(size_t u, Graph& grComp, int lastEdgeInd = -1) {
	usedImp[u] = 1;
	size_t impSonsCount = 0;
	if (grComp.impVertex[u]) {
		impSonsCount = 2;
	}

	std::vector<Edge> impSons;
	size_t addBridges = 0;
	for (size_t i = 0; i != grComp.gr[u].size(); ++i) {
		auto [v, ind] = grComp.gr[u][i];

		if (usedImp[v]) {
			continue;
		}

		std::array<size_t, 3> sonResult = ImpVertexDfs(v, grComp, static_cast<int>(ind));
		addBridges += sonResult[2];

		if (sonResult[1] == 0) {
			addBridges += grComp.edges[ind].w;
			usedImp[v] = 2;
			deleteEdge[ind] = 1;
			continue;
		}

		grComp.edges[ind].u = u;
		grComp.edges[ind].v = sonResult[0];
		
		++impSonsCount;
		impSons.push_back(grComp.edges[ind]);
		impSons.back().u = ind;
	}

	if (impSonsCount == 1) {
		deleteEdge[impSons.back().u] = 1;
		usedImp[u] = 2;

		if (lastEdgeInd != -1) {
			grComp.edges[lastEdgeInd].w += impSons.back().w;
		} else {
			addBridges += impSons.back().w;
		}
			
		u = impSons.back().v;
	}

	return {u, impSonsCount, addBridges};
}

std::vector<size_t> answer;
void Solve(size_t l, size_t r, size_t n, const std::vector<Edge>& edges, size_t bridgeCount) {
	Graph gr(n);
	std::vector<Edge> impEdges;

	for (Edge edge : edges) {
		if (edge.r <= l || r <= edge.l) {
			continue;
		}

		if (edge.l <= l && r <= edge.r) {
			gr.AddEdge(edge);
		}
		else {
			impEdges.push_back(edge);
		}
	}

	if (l + 1 == r) {
		gr.FindBridges();

		for (size_t i = 0; i != gr.edgeCount; ++i) {
			if (gr.isBridge[i]) {
				bridgeCount += gr.edges[i].w;
			}
		}

		answer[l] = bridgeCount;
		return;
	}

	Graph grComp = gr.GetCompressedGraph();
	for (Edge& edge : impEdges) {
		edge.u = gr.newVertex[edge.u];
		edge.v = gr.newVertex[edge.v];

		if (edge.u == edge.v) {
			continue;
		}

		grComp.impVertex[edge.u] = 1;
		grComp.impVertex[edge.v] = 1;
	}

	isImp.clear();
	usedImp.clear();
	deleteEdge.clear();
	isImp.resize(grComp.vertexCount);
	usedImp.resize(grComp.vertexCount);
	deleteEdge.resize(grComp.edgeCount);
	for (size_t i = 0; i != grComp.vertexCount; ++i) {
		if (!usedImp[i]) {
			std::array<size_t, 3> result = ImpVertexDfs(i, grComp);
			bridgeCount += result[2];

			if (result[1] == 0) {
				usedImp[i] = 2;
			}
		}
	}

	size_t deletedVertex = 0;
	std::vector<size_t> savedVertexs;
	std::vector<size_t> newVertex(grComp.vertexCount);
	for (size_t i = 0; i != grComp.vertexCount; ++i) {
		deletedVertex += (usedImp[i] == 2);

		if (usedImp[i] != 2) {
			newVertex[i] = savedVertexs.size();
			savedVertexs.push_back(i);
		} else {
			newVertex[i] = grComp.vertexCount + 1;
		}
	}
	
	std::vector<Edge> leftEdges;
	for (size_t i = 0; i != grComp.edgeCount; ++i) {
		if (deleteEdge[i]) {
			continue;
		}

		Edge edge = grComp.edges[i];
		edge.u = newVertex[edge.u];
		edge.v = newVertex[edge.v];

		leftEdges.push_back(edge);
	}

	for (Edge edge : impEdges) {
		if (edge.u == edge.v) {
			continue;
		}

		edge.u = newVertex[edge.u];
		edge.v = newVertex[edge.v];

		leftEdges.push_back(edge);
	}

	size_t mid = l + (r - l) / 2;
	Solve(l, mid, grComp.vertexCount - deletedVertex, leftEdges, bridgeCount);
	Solve(mid, r, grComp.vertexCount - deletedVertex, leftEdges, bridgeCount);
}

int main() {
	std::ios_base::sync_with_stdio(false);
	std::cin.tie(nullptr);
	
	// freopen("bridges3.in", "r", stdin);
	// freopen("bridges3.out", "w", stdout);

	size_t vertexCount, queryCount;
	std::cin >> vertexCount >> queryCount;

	answer.resize(queryCount);
	std::vector<Edge> edges;
	std::map<std::pair<size_t, size_t>, int> mp;
	for (size_t i = 0; i != queryCount; ++i) {
		std::string type;
		std::cin >> type;
		size_t u, v;
		std::cin >> u >> v;

		--u;
		--v;

		if (type == "ADD") {
			mp[{u, v}] = static_cast<int>(i);
			mp[{v, u}] = static_cast<int>(i);
		} else {
			int lastInd = mp[{u, v}];

			Edge edge(u, v, 1);
			edge.l = lastInd;
			edge.r = i;

			edges.push_back(edge);

			mp[{u, v}] = -1;
			mp[{v, u}] = -1;
		}
	}

	for (auto [pr, lastInd] : mp) {
		if (lastInd != -1 && (pr.first < pr.second)) {
			Edge edge(pr.first, pr.second, 1);

			edge.l = lastInd;
			edge.r = queryCount;

			edges.push_back(edge);
		}
	}

	Solve(0, queryCount, vertexCount, edges, 0);

	for (size_t i = 0; i != queryCount; ++i) {
		std::cout << answer[i] << '\n';
	}
}