#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
#include <numeric>

struct Edge {
	size_t u;
	size_t v;

	Edge() { u = v = 0; }
	Edge(size_t u, size_t v) : u(u), v(v) {}
};

std::vector<size_t> parent;

size_t GetParent(size_t u) {
	if (u == parent[u]) {
		return u;
	}

	return GetParent(parent[u]);
}

std::vector<std::vector<Edge>> tree;

void AddVertex(size_t v, size_t lv, size_t rv, size_t l, size_t r, Edge edge) {
	if (rv <= l || r <= lv) {
		return;
	}

	if (l <= lv && rv <= r) {
		tree[v].push_back(edge);
		return;
	}

	int m = (lv + rv) / 2;
	AddVertex(2 * v + 1, lv, m, l, r, edge);
	AddVertex(2 * v + 2, m, rv, l, r, edge);
}

int compCount = 0;
void Unite(size_t a, size_t b) {
	a = GetParent(a);
	b = GetParent(b);

	if (a == b) {
		return;
	}

	--compCount;
	if (rand() % 2) {
		parent[a] = b;
	}
	else {
		parent[b] = a;
	}
}

std::vector<int> ans;
void CalcAnswer(size_t v, size_t lv, size_t rv) {
	std::vector<std::pair<size_t, size_t>> lastVersion;
	for (size_t i = 0; i != tree[v].size(); ++i) {
		Edge edge = tree[v][i];

		size_t pu = GetParent(edge.u);
		size_t pv = GetParent(edge.v);

		tree[v][i] = {pu, pv};

		lastVersion.emplace_back(parent[pu], parent[pv]);
		Unite(pu, pv);
	}

	if (lv + 1 == rv) {
		ans[lv] = compCount;
	}
	else {
		size_t m = (lv + rv) / 2;
		CalcAnswer(2 * v + 1, lv, m);
		CalcAnswer(2 * v + 2, m, rv);
	}

	std::reverse(lastVersion.begin(), lastVersion.end());
	std::reverse(tree[v].begin(), tree[v].end());
	for (size_t i = 0; i != lastVersion.size(); ++i) {
		size_t pu = tree[v][i].u;
		size_t pv = tree[v][i].v;

		parent[pu] = lastVersion[i].first;
		parent[pv] = lastVersion[i].second;

		compCount += (parent[pu] != parent[pv]);
	}
}

int main() {
	size_t n, q;
	std::cin >> n >> q;

	ans.resize(q);
	tree.resize(4 * q);
	parent.resize(n);
	iota(parent.begin(), parent.end(), 0);

	compCount = n;
	std::map<std::pair<size_t, size_t>, size_t> lastEnter;
	std::vector<size_t> indQuery;
	for (size_t i = 0; i != q; ++i) {
		char type;
		std::cin >> type;

		if (type == '+') {
			size_t u, v;
			std::cin >> u >> v;
			--u;
			--v;

			lastEnter[std::make_pair(u, v)] = i + 1;
		}
		else if (type == '-') {
			size_t u, v;
			std::cin >> u >> v;
			--u;
			--v;

			int lastEdgeEnter = lastEnter[std::make_pair(u, v)] - 1;
			AddVertex(0, 0, q, lastEdgeEnter, i, {u, v});

			lastEnter[std::make_pair(u, v)] = 0;
		}
		else {
			indQuery.push_back(i);
		}
	}

	for (auto [vertPair, ind] : lastEnter) {
		if (ind != 0) {
			AddVertex(0, 0, q, ind - 1, q, {vertPair.first, vertPair.second});
		}
	}

	CalcAnswer(0, 0, q);
	for (auto ind : indQuery) {
		std::cout << ans[ind] << '\n';
	}
}