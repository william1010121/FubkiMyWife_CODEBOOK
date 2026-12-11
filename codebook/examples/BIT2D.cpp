BIT2D bit(n, m); // 1-base inclusive [x1..x2] x [y1..y2]
bit.add(1, 2, 3, 4, 10); // add +10 to rectangle
bit.add(2, 2, 2, 2, -5); // point update
ll s = bit.qry(1, 1, 3, 4); // rectangle sum (ll)
