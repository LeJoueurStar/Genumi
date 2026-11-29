/* Maths avancées locales : probabilités conditionnelles, intégrales simples, problèmes d'évaluation. */
#include <string.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "advanced.h"

#define EPS 1e-8
static double dabs(double x) { return x < 0 ? -x : x; }
static void put(char *o, int cap, const char *s) { int n=(int)strlen(s); if(n>cap-1)n=cap-1; memcpy(o,s,n); o[n]=0; }
static void add(char *o, int cap, const char *s) { int l=(int)strlen(o), n=(int)strlen(s); if(l+n>cap-1)n=cap-1-l; if(n>0){memcpy(o+l,s,n); o[l+n]=0;} }
static void fmt_num(double v, char *s) {
  if (dabs(v) < 0.0000005) v = 0;
  bool neg = v < 0; double a = neg ? -v : v;
  uint64_t sc = (uint64_t)(a * 1000000.0 + 0.5);
  uint64_t ip = sc / 1000000, fp = sc % 1000000;
  char buf[32]; int k=0; uint64_t t=ip; do { buf[k++]=(char)('0'+t%10); t/=10; } while(t);
  int n=0; if(neg) s[n++]='-'; while(k) s[n++]=buf[--k]; s[n]=0;
  if (fp) { char f[7]; for(int i=5;i>=0;i--){f[i]=(char)('0'+fp%10); fp/=10;} f[6]=0; int end=6; while(end>0&&f[end-1]=='0')end--; s[n++]=','; for(int i=0;i<end;i++) s[n++]=f[i]; s[n]=0; }
}
static bool scan_num_at(const char *s, double *v, int *len) {
  int i=0; double sign=1;
  while(s[i]==' ') i++;
  if(s[i]=='+'||s[i]=='-'){ if(s[i]=='-') sign=-1; i++; }
  double x=0; int nd=0;
  while(s[i]>='0'&&s[i]<='9'){ x=x*10+(s[i++]-'0'); nd++; }
  if(s[i]=='.'){ i++; double f=0.1; while(s[i]>='0'&&s[i]<='9'){ x+=(s[i++]-'0')*f; f*=0.1; nd++; } }
  if(!nd) return false;
  *v=sign*x; *len=i; return true;
}
static bool find_num(const char *s, double *v) { for(int i=0;s[i];i++){ int l; if(scan_num_at(s+i,v,&l)) return true; } return false; }
static bool scan_q_num(const char *s, double *v) {
  int l; double ip;
  if(!scan_num_at(s,&ip,&l)) return false;
  s+=l; while(*s==' ') s++;
  if(*s>='0'&&*s<='9') { double f=0.1, frac=0; while(*s>='0'&&*s<='9'){ frac+=(*s-'0')*f; f*=0.1; s++; } *v=ip+frac; return true; }
  *v=ip; return true;
}

static void fold_ev(const char *src, char *dst, int cap) {
  int n=0;
  for(int i=0; src[i] && n<cap-1; ) {
    unsigned char c=(unsigned char)src[i];
    if(c==0xE2 && (unsigned char)src[i+1]==0x88 && (unsigned char)src[i+2]==0xA9){ i+=3; continue; }
    if(c>='A'&&c<='Z'){ dst[n++]=(char)(c+32); i++; }
    else if(c>='a'&&c<='z'){ dst[n++]=(char)c; i++; }
    else if(c==' ') {
      if(!strncmp(src+i," et ",4)){ i+=4; continue; }
      if(!strncmp(src+i," n ",3)){ i+=3; continue; }
      if(!strncmp(src+i," inter ",7)){ i+=7; continue; }
      i++;
    } else i++;
  }
  dst[n]=0;
}
static bool parse_p(const char *q, const char *target, double *out) {
  const char *p=q;
  while((p=strstr(p,"p("))) {
    p+=2; char ev[32]; int i=0;
    while(*p && *p!=')' && i<31) ev[i++]=*p++;
    ev[i]=0;
    if(*p!=')') return false;
    p++;
    char key[32]; fold_ev(ev,key,sizeof key);
    if(strcmp(key,target)) continue;
    while(*p==' ') p++;
    if(*p!='=') return false;
    p++;
    double v;
    if(!scan_q_num(p,&v)) return false;
    *out=v; return true;
  }
  return false;
}
static bool prob_answer(const char *q, char *out, int cap) {
  if(!strstr(q,"sachant")) return false;
  double pa,pb,pab;
  if(!parse_p(q,"a",&pa)||!parse_p(q,"b",&pb)||!parse_p(q,"ab",&pab)) return false;
  bool ab = strstr(q,"a sachant b")!=NULL;
  bool ba = strstr(q,"b sachant a")!=NULL;
  if(!ab&&!ba) return false;
  double denom = ab?pb:pa;
  if(dabs(denom)<EPS){ put(out,cap,"P(A sachant B) = P(A et B) / P(B) ; denominateur nul ici."); return true; }
  double r=pab/denom;
  char s1[32],s2[32],s3[32]; fmt_num(pab,s1); fmt_num(denom,s2); fmt_num(r,s3);
  put(out,cap, ab?"P(A sachant B) = P(A et B) / P(B) = ":"P(B sachant A) = P(A et B) / P(A) = ");
  add(out,cap,s1); add(out,cap," / "); add(out,cap,s2); add(out,cap," = "); add(out,cap,s3);
  return true;
}

typedef struct { double a,b,c; } Poly;
static bool parse_simple(const char *s, Poly *p) {
  double coef[3]={0,0,0}; const char *t=s; bool any=false;
  p->a=p->b=p->c=0;
  while(*t) {
    while(*t==' ') t++;
    if(!*t) break;
    int sign=1;
    if(*t=='+') t++; else if(*t=='-'){ sign=-1; t++; }
    while(*t==' ') t++;
    double c=1; bool hn=false;
    if((*t>='0'&&*t<='9')||*t=='.'){ int l; if(!scan_num_at(t,&c,&l)) return false; t+=l; hn=true; }
    while(*t==' ') t++;
    int deg=0;
    if(*t=='x'){ deg=1; t++; while(*t==' ') t++; if(*t=='^'){ t++; while(*t==' ') t++; int e=0,nd=0; while(*t>='0'&&*t<='9'){ e=e*10+(*t++-'0'); nd++; } if(!nd||e!=2) return false; deg=2; } }
    if(!hn && deg==0) return false;
    coef[deg]+=sign*c; any=true;
  }
  if(!any) return false;
  p->a=coef[2]; p->b=coef[1]; p->c=coef[0];
  return true;
}
static bool integral_answer(const char *q, char *out, int cap) {
  const char *p=strstr(q,"integrale");
  if(!p) return false;
  p+=9; while(*p==' ') p++;
  if(!strncmp(p,"de ",3)){ p+=3; while(*p==' ') p++; }
  const char *de=strstr(p," de ");
  if(!de) return false;
  char e[160]; int n=(int)(de-p); if(n<=0||n>=160) return false;
  memcpy(e,p,n); e[n]=0;
  const char *b=de+4; while(*b==' ') b++;
  const char *aa=strstr(b," a ");
  if(!aa) return false;
  char lb[32]; int nl=(int)(aa-b); if(nl<=0||nl>=32) return false;
  memcpy(lb,b,nl); lb[nl]=0;
  double lo,hi; int l;
  if(!scan_num_at(lb,&lo,&l)||!scan_num_at(aa+3,&hi,&l)) return false;
  Poly f;
  if(!parse_simple(e,&f)) return false;
  double Flo=f.a/3.0*lo*lo*lo+f.b/2.0*lo*lo+f.c*lo;
  double Fhi=f.a/3.0*hi*hi*hi+f.b/2.0*hi*hi+f.c*hi;
  char s[32]; fmt_num(Fhi-Flo,s);
  put(out,cap,"Integrale de f(x) dx = F(b)-F(a) = "); add(out,cap,s);
  return true;
}
static bool word_problem_answer(const char *q, char *out, int cap) {
  bool discount = strstr(q,"solde")||strstr(q,"remise")||strstr(q,"diminue")||strstr(q,"reduction");
  bool tax = strstr(q,"tva")||strstr(q,"augmente")||strstr(q,"augmentation");
  if(!discount&&!tax) return false;
  const char *pc=strchr(q,'%');
  if(!pc) return false;
  const char *s=pc-1; while(s>q&&s[-1]>='0'&&s[-1]<='9') s--;
  if(s==pc) return false;
  char ps[32]; int len=(int)(pc-s); if(len<=0||len>=32) return false;
  memcpy(ps,s,len); ps[len]=0;
  double price,p; int l;
  if(!find_num(q,&price)||!scan_num_at(ps,&p,&l)) return false;
  double factor = discount?1.0-p/100.0:1.0+p/100.0;
  double res=price*factor;
  char a[32],b[32],c[32],d[32];
  fmt_num(price,a); fmt_num(p,b); fmt_num(factor,c); fmt_num(res,d);
  put(out,cap, discount?"Prix apres remise : ":"Prix apres TVA/augmentation : ");
  add(out,cap,a); add(out,cap," x (1 "); add(out,cap, discount?"- ":"+ "); add(out,cap,b); add(out,cap,"/100) = "); add(out,cap,a); add(out,cap," x "); add(out,cap,c); add(out,cap," = "); add(out,cap,d); add(out,cap," EUR");
  return true;
}
bool advanced_answer(const char *q, char *out, int cap) {
  return prob_answer(q,out,cap) || integral_answer(q,out,cap) || word_problem_answer(q,out,cap);
}
