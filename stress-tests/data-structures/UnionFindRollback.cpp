#include "../utilities/template.h"

#include "../../content/data-structures/UnionFindRollback.h"

int main() {
	rep(it,0,1000) {
		int n = 1 + rand() % 10;
		RollbackUF uf(n);
		vi id(n);
		iota(all(id), 0);
		vector<pair<int, vi>> history = {{uf.time(), id}};

		rep(step,0,100) {
			if (rand() % 4 == 0) {
				int k = rand() % sz(history);
				history.resize(k + 1);
				uf.rollback(history[k].first);
				id = history[k].second;
				assert(uf.time() == history[k].first);
			} else {
				int a = rand() % n, b = rand() % n;
				int x = id[a], y = id[b];
				bool merged = uf.join(a, b);
				assert(merged == (x != y));
				replace(all(id), x, y);
				history.emplace_back(uf.time(), id);
			}

			rep(i,0,n) {
				assert(uf.size(i) == count(all(id), id[i]));
				rep(j,0,n)
					assert((uf.find(i) == uf.find(j)) ==
					       (id[i] == id[j]));
			}
		}
	}
	cout << "Tests passed!" << endl;
}
