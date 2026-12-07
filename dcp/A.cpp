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
std::vector<size_t> compSize;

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
	if (compSize[a] < compSize[b]) {
		parent[a] = b;
		compSize[b] += compSize[a];
	}
	else {
		parent[b] = a;
		compSize[a] += compSize[b];
	}
}

std::vector<int> ans;
void CalcAnswer(size_t v, size_t lv, size_t rv) {
	std::vector<std::pair<size_t, size_t>> lastParent;
	std::vector<std::pair<size_t, size_t>> lastSize;

	for (size_t i = 0; i != tree[v].size(); ++i) {
		Edge edge = tree[v][i];

		size_t pu = GetParent(edge.u);
		size_t pv = GetParent(edge.v);

		tree[v][i] = {pu, pv};

		lastParent.emplace_back(parent[pu], parent[pv]);
		lastSize.emplace_back(compSize[pu], compSize[pv]);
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

	std::reverse(lastParent.begin(), lastParent.end());
	std::reverse(lastSize.begin(), lastSize.end());
	std::reverse(tree[v].begin(), tree[v].end());
	for (size_t i = 0; i != lastParent.size(); ++i) {
		size_t pu = tree[v][i].u;
		size_t pv = tree[v][i].v;

		parent[pu] = lastParent[i].first;
		parent[pv] = lastParent[i].second;
		compSize[pu] = lastSize[i].first;
		compSize[pv] = lastSize[i].second;

		compCount += (parent[pu] != parent[pv]);
	}
}

int main() {
	// freopen("connect.in", "r", stdin);
	// freopen("connect.out", "w", stdout);

	size_t n, q;
	std::cin >> n >> q;

	if (q == 0) {
		return 0;
	}

	ans.resize(q);
	tree.resize(4 * (q + 1));
	compSize.resize(n, 1);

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
			lastEnter[std::make_pair(v, u)] = i + 1;
		}
		else if (type == '-') {
			size_t u, v;
			std::cin >> u >> v;
			--u;
			--v;

			int lastEdgeEnter = lastEnter[std::make_pair(u, v)] - 1;
			AddVertex(0, 0, q, lastEdgeEnter, i, {u, v});

			lastEnter[std::make_pair(u, v)] = 0;
			lastEnter[std::make_pair(v, u)] = 0;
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