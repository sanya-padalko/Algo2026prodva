#include <iostream>
#include <vector>
#include <numeric>
#include <map>

std::vector<std::vector<size_t>> graph;
std::vector<size_t> tin, tout, depth;
std::vector<std::vector<size_t>> up;
size_t timer = 0;

void Dfs(size_t u, size_t depthValue) {
	tin[u] = timer++;
	depth[u] = depthValue;

	for (size_t v : graph[u]) {
		up[v][0] = u;
		Dfs(v, depthValue + 1);
	}

	tout[u] = timer;
}

bool IsAnc(size_t u, size_t v) {
	return tin[u] <= tin[v] && tout[v] <= tout[u];
}

int logN = 0;
size_t GetLca(size_t u, size_t v) {
	if (IsAnc(u, v)) {
		return u;
	}

	if (IsAnc(v, u)) {
		return v;
	}

	for (size_t i = logN; i-- > 0;) {
		if (!IsAnc(up[u][i], v)) {
			u = up[u][i];
		}
	}

	return up[u][0];
}

std::map<size_t, std::vector<size_t>> secondGraph;
std::map<size_t, int> add;
size_t extraEdgesCount = 0;

int CalcDfs(size_t u, size_t parent) {
	int sum = add[u];

	for (auto v : secondGraph[u]) {
		if (u == v) {
			continue;
		}

		sum += CalcDfs(v, u);
	}

	if (sum > 0) {
		extraEdgesCount += depth[u] - depth[parent];
	}

	return sum;
}

int main() {
	// freopen("bridges2.in", "r", stdin);
	// freopen("bridges2.out", "w", stdout);
	
	size_t vertexCount = 0, queryCount = 0;
	std::cin >> vertexCount >> queryCount;

	tin.resize(vertexCount);
	tout.resize(vertexCount);
	depth.resize(vertexCount);
	
	while ((1 << logN) < vertexCount)
		++logN;

	up.resize(vertexCount);
	for (size_t i = 0; i < vertexCount; ++i) {
		up[i].resize(logN, 0);
	}

	graph.resize(vertexCount);
	for (size_t i = 1; i != vertexCount; ++i) {
		size_t par;
		std::cin >> par;
		--par;

		graph[par].push_back(i);
	}

	Dfs(0, 0);
	for (size_t i = 1; i != logN; ++i) {
		for (size_t vertex = 0; vertex != vertexCount; ++vertex) {
			up[vertex][i] = up[up[vertex][i - 1]][i - 1];
		}
	}

	for (size_t i = 0; i != queryCount; ++i) {
		size_t changeCount = 0;
		std::cin >> changeCount;

		if (changeCount == 0) {
			std::cout << vertexCount - 1 << '\n';
			continue;
		}
		
		std::vector<std::pair<size_t, size_t>> queryEdges;
		std::vector<std::pair<size_t, size_t>> nodesQuery;
		for (size_t j = 0; j != changeCount; ++j) {
			size_t u, v;
			std::cin >> u >> v;
			
			--u;
			--v;

			nodesQuery.emplace_back(tin[u], u);
			nodesQuery.emplace_back(tin[v], v);

			queryEdges.emplace_back(u, v);
		}

		std::sort(nodesQuery.begin(), nodesQuery.end());
		std::vector<std::pair<size_t, size_t>> realNodes;
		for (size_t j = 0; j != nodesQuery.size() - 1; ++j) {
			size_t cur = nodesQuery[j].second;
			size_t next = nodesQuery[j + 1].second;

			if (realNodes.empty() || realNodes.back().second != cur) {
				realNodes.emplace_back(tin[cur], cur);
			}

			if (cur == next) {
				continue;
			}

			size_t lca = GetLca(cur, next);
			if (realNodes.back().second != lca) {
				realNodes.emplace_back(tin[lca], lca);
			}

			if (realNodes.back().second != next) {
				realNodes.emplace_back(tin[next], next);
			}
		}

		if (realNodes.empty() || realNodes.back().second != nodesQuery.back().second) {
			realNodes.emplace_back(nodesQuery.back());
		}

		std::sort(realNodes.begin(), realNodes.end());
		std::vector<size_t> st;
		for (auto [timeIn, u] : realNodes) {
			while (!st.empty() && !IsAnc(st.back(), u)) {
				st.pop_back();
			}

			if (!st.empty()) {
				secondGraph[st.back()].emplace_back(u);
			}

			st.push_back(u);
		}

		for (auto [u, v] : queryEdges) {
			if (u == v) {
				continue;
			}

			++add[u];
			++add[v];
			add[GetLca(u, v)] -= 2;
		}

		CalcDfs(realNodes[0].second, realNodes[0].second);
		std::cout << vertexCount - 1 - extraEdgesCount << '\n';

		secondGraph.clear();
		add.clear();
		extraEdgesCount = 0;
	}
}