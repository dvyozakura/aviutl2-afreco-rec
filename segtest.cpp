#include <cstdio>
#include <vector>
#include "seg.inc"
// 10ms 窓のピーク列を作る: 区間 (秒) に声
static std::vector<unsigned short> make(double total, std::vector<std::pair<double,double>> v, int noise=30, int voice=8000){
  int nw = (int)(total*100+0.5); std::vector<unsigned short> pk(nw, noise);
  for (auto& p: v) for (int w=(int)(p.first*100); w<(int)(p.second*100) && w<nw; w++) pk[w]=voice;
  return pk;
}
static void run(const char* name, std::vector<unsigned short> pk, int th, int tt, int sp, int gap, int rate=30, int scale=1){
  int sr=48000; unsigned long long win=480, nw=pk.size(), ns=nw*win;
  SEG out[MAXSEG]; int n=compute_segments(pk.data(),nw,win,ns,sr,rate,scale,th,tt,sp,gap,out,MAXSEG);
  printf("%-28s n=%d\n", name, n);
  int prevEnd=-1;
  for(int i=0;i<n;i++){
    printf("   [%d] %.3f-%.3f s  frame %d len %d (end %d)%s\n", i, out[i].s0/(double)sr, out[i].s1/(double)sr, out[i].f, out[i].len, out[i].f+out[i].len,
      out[i].f < prevEnd ? "  !!OVERLAP" : "");
    // check head aligned to frame boundary
    double fs = (double)out[i].f*sr*scale/rate; if (out[i].s0 - fs > 1 || fs - out[i].s0 > 1) printf("   !!not aligned\n");
    prevEnd = out[i].f+out[i].len;
  }
}
int main(){
  auto a = make(10, {{1.0,2.5},{3.5,5.0},{5.3,6.0},{8.0,9.0}});
  run("trim off / split off", a, 0,0,0,600);
  run("head+tail", a, 1,1,0,600);
  run("split 0.6s, head+tail", a, 1,1,1,600);
  run("split 0.6s, no trims", a, 0,0,1,600);
  run("split 1.5s", a, 1,1,1,1500);
  run("split 0.3s", a, 1,1,1,300);
  run("split 0.6s @29.97", a, 1,1,1,600, 30000,1001);
  run("all silent", make(5,{}), 1,1,1,600);
  run("voice to the very end", make(4,{{0.0,1.0},{2.0,4.0}}), 1,1,1,600);
}
