pll exgcd(ll a, ll b) { // a,b>=0; arithmetic must fit ll.
  if (!b) return {1, 0};
  auto [x, y] = exgcd(b, a % b);
  return {y, x - y * (a / b)};
}
// ax+by=res (a>=0,b>0,g|res): (x,y)=exgcd(a,b)*(res/g);
// x'=x mod (b/g) in [0,b/g), y'=y-(x'-x)/(b/g)*(a/g).
