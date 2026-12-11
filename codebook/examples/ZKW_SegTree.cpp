ZKW seg(a); // a: vector<ll>, 0-base [l, r)
seg.add(1, 4, 5); // add +5 to [1, 4)
ll sum = seg.qry(0, 4); // sum on [0, 4)
