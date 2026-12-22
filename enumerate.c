/* all graphs without isolated vertices with e edges (e<=EM), up to iso; for r: graphs on 2r+2 vertices (padding with isolated) with no disjoint r-sets A,B with no edge between. */
typedef unsigned long long u64;typedef unsigned u32;typedef unsigned short u16;
int printf(const char*,...);void*malloc(__SIZE_TYPE__);void*calloc(__SIZE_TYPE__,__SIZE_TYPE__);void*realloc(void*,__SIZE_TYPE__);void free(void*);int atoi(const char*);int fflush(void*);int memcmp(const void*,const void*,__SIZE_TYPE__);void exit(int);
#define P 30
#define EM 15
typedef struct{unsigned char n,m,e[EM][2];}G;
static u64 mx(u64 x){x+=0x9e3779b97f4a7c15ULL;x=(x^x>>30)*0xbf58476d1ce4e5b9ULL;x=(x^x>>27)*0x94d049bb133111ebULL;return x^x>>31;}
static u64 inv(const G*g,u64*c){int n=g->n;u32 a[P]={0};for(int i=0;i<g->m;i++){a[g->e[i][0]]|=1u<<g->e[i][1];a[g->e[i][1]]|=1u<<g->e[i][0];}
 for(int v=0;v<n;v++)c[v]=mx(__builtin_popcount(a[v]));
 for(int r=0;r<5;r++){u64 d[P];for(int v=0;v<n;v++){u64 s=0;for(u32 f=a[v];f;f&=f-1){int u=__builtin_ctz(f);s+=mx(c[u]+77*__builtin_popcount(a[u]&a[v]));}d[v]=mx(c[v]*3+s);}for(int v=0;v<n;v++)c[v]=d[v];}
 u64 z=n*64+g->m;for(int v=0;v<n;v++)z+=mx(c[v]);return mx(z);}
static u64 ca[P],cb[P];static u32 A[P],B[P];static int nn,mp[P],usd[P],od[P];
static int iso(int d){if(d==nn)return 1;int v=od[d];for(int w=0;w<nn;w++)if(!usd[w]&&ca[v]==cb[w]){int ok=1;for(int i=0;i<d;i++)if((A[v]>>od[i]&1)!=(B[w]>>mp[od[i]]&1)){ok=0;break;}if(ok){usd[w]=1;mp[v]=w;if(iso(d+1)){usd[w]=0;return 1;}usd[w]=0;}}return 0;}
static void adj(const G*g,u32*a){for(int i=0;i<P;i++)a[i]=0;for(int i=0;i<g->m;i++){a[g->e[i][0]]|=1u<<g->e[i][1];a[g->e[i][1]]|=1u<<g->e[i][0];}}
typedef struct{G*a;u64*h;u32*nx,*hd;u32 n,c;}L;
static void put(L*l,const G*g){u64 z=inv(g,ca);if(l->n>=l->c){l->c=l->c?2*l->c:1024;l->a=realloc(l->a,(u64)l->c*sizeof(G));l->h=realloc(l->h,8ULL*l->c);l->nx=realloc(l->nx,4ULL*l->c);free(l->hd);l->hd=calloc(l->c,4);if(!l->a||!l->hd||!l->h||!l->nx){printf("memory\n");exit(1);}for(u32 i=0;i<l->n;i++){u32 b=l->h[i]&(l->c-1);l->nx[i]=l->hd[b];l->hd[b]=i+1;}}
 u32 b=z&(l->c-1);int f=0;for(u32 q=l->hd[b];q;q=l->nx[q-1])if(l->h[q-1]==z&&l->a[q-1].n==g->n){nn=g->n;if(!f){f=1;adj(g,A);/*order: BFS-like*/u32 s=0;for(int i=0;i<nn;i++){int bv=-1,bs=-1;for(int v=0;v<nn;v++)if(!(s>>v&1)){int k=__builtin_popcount(A[v]&s)*32+__builtin_popcount(A[v]);if(k>bs){bs=k;bv=v;}}od[i]=bv;s|=1u<<bv;}}
  adj(l->a+q-1,B);inv(l->a+q-1,cb);if(iso(0))return;}
 l->a[l->n]=*g;l->h[l->n]=z;l->nx[l->n]=l->hd[b];l->hd[b]=++l->n;}
/* good(H,n=2r+h): after deleting any h vertices no union of components has order r */
static int R;
static int bal(const u32*a,int n0,int tot,u32 del,int nd){ /* tot vertices incl isolated; del among first n0 */
 u32 left=((n0==32?0:1u<<n0)-1)&~del;int iso0=tot-n0; u32 ss=1;while(left){u32 s=left&-left,f=s;while(f){int v=__builtin_ctz(f);f&=f-1;u32 w=a[v]&left&~s;s|=w;f|=w;}left&=~s;ss|=ss<<__builtin_popcount(s);}
 /* isolated remaining: iso0-(H-nd) handled by caller */ return ss;}
static int good(const G*g,int r,int h){u32 a[P];adj(g,a);int n0=g->n,tot=2*r+h,I=tot-n0;if(I<0)return -1;
 for(int d=0;d<=h&&d<=n0;d++){if(h-d>I)continue;int i=I-(h-d);/* choose d from n0 */u32 s=(1u<<d)-1;for(;;){u32 ss=bal(a,n0,tot,s,d);/* need x in ss, r-i<=x<=r */int lo=r-i;if(lo<0)lo=0;if(ss>>lo&((2u<<(r-lo))-1))return 0;if(!d)break;u32 c=s&-s,q=s+c;s=(((q^s)>>2)/c)|q;if(s>>n0)break;}}return 1;}
int main(int c,char**v){int em=atoi(v[1]),h=atoi(v[2]),rm=atoi(v[3]);int fnd[40]={0};L l={0};G g0={0};put(&l,&g0);
 for(int e=1;e<=em;e++){L o={0};for(u32 i=0;i<l.n;i++){G g=l.a[i];int n=g.n;for(int x=0;x<n;x++)for(int y=x+1;y<=n;y++){int dup=0;if(y<n)for(int k=0;k<g.m;k++)if((g.e[k][0]==x&&g.e[k][1]==y)||(g.e[k][0]==y&&g.e[k][1]==x))dup=1;if(dup)continue;G k=g;k.e[k.m][0]=x;k.e[k.m++][1]=y;if(y==n)k.n++;put(&o,&k);}
   {G k=g;k.e[k.m][0]=n;k.e[k.m++][1]=n+1;k.n+=2;put(&o,&k);}}
  printf("e=%d graphs %u",e,o.n);
  for(int r=2;r<=rm;r++)if(!fnd[r]){u32 cnt=0,ex=0;for(u32 i=0;i<o.n;i++)if(good(o.a+i,r,h)==1){cnt++;ex=i;}if(cnt){fnd[r]=e;printf(" | r=%d min=%d (%u) ex:",r,e,cnt);for(int k=0;k<e;k++)printf(" %d-%d",o.a[ex].e[k][0],o.a[ex].e[k][1]);}}
  printf("\n");fflush(0);free(l.a);free(l.h);free(l.nx);free(l.hd);l=o;}
 return 0;}
