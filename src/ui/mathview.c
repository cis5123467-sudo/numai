#include "mathview.h"

#include <ctype.h>
#include <string.h>

enum { LayoutLimit = 110, LayoutChars = 112 };
typedef enum { Text, Placeholder, Adjacent, Fraction, Radical, Raised, Lowered, Parentheses } LayoutKind;
typedef struct {
    LayoutKind kind;
    int a,b;
    MathBox box;
    const char *text, *start, *end;
    int length;
    char single;
    bool small;
} Layout;
static Layout layouts[LayoutLimit];
static int count;
static bool overflow, large, editing;
static const char *cursor;
static MathCaret caret;
static int caret_depth;

static int max(int a,int b) { return a>b ? a:b; }

static int item(Layout layout) {
    if (count == LayoutLimit-1) { overflow = true; return 0; }
    layouts[++count] = layout;
    return count;
}

static int char_width(bool small) { return small ? (large ? 7 : 4) : (large ? 9 : 7); }
static int half_height(bool small) { return small ? (large ? 7 : 4) : (large ? 9 : 7); }
static int parenthesis_width(bool small) { return large && !small ? 7 : 5; }
static int script_overlap(void) { return large ? 5 : 4; }

static int leaf(const char *text,int length,char one,bool small) {
    int half = half_height(small);
    return item((Layout){.kind=Text,.box={char_width(small)*(one?1:length),half,half},
                          .text=text,.length=length,.single=one,.small=small,
                          .start=text,.end=text ? text+length : NULL});
}

static int join(LayoutKind kind,int a,int b) {
    if (!a || (kind != Radical && kind != Parentheses && !b)) { overflow = true; return 0; }
    MathBox left = layouts[a].box, right = layouts[b].box, box;
    switch (kind) {
        case Fraction:
            box = (MathBox){max(left.width,right.width)+(large ? 8 : 4),
                            left.above+left.below+(large ? 2 : 3),right.above+right.below+3};
            break;
        case Radical: box = (MathBox){left.width+13,left.above+4,max(left.below,half_height(false))}; break;
        case Raised:
            box = (MathBox){left.width+right.width+1,
                            max(left.above,left.above+right.above+right.below-script_overlap()),left.below};
            break;
        case Lowered:
            box = (MathBox){left.width+right.width+1,left.above,max(left.below,left.below+right.above+right.below-5)};
            break;
        case Parentheses: {
            int bracket_width = parenthesis_width(layouts[a].small);
            box = (MathBox){max(left.width, char_width(layouts[a].small)) + 2 * bracket_width,
                            left.above+large,left.below+large};
            break;
        }
        default:
            box = (MathBox){left.width+right.width,max(left.above,right.above),max(left.below,right.below)};
            break;
    }
    return item((Layout){.kind=kind,.a=a,.b=b,.box=box,.small=layouts[a].small});
}

static const char *closing(const char *first,const char *end) {
    int depth = 0;
    for (const char *p=first;p<end;p++) {
        if (*p=='(') depth++;
        if (*p==')' && --depth==0) return p;
    }
    return NULL;
}

static bool unary_mark(const char *start,const char *p,const char *end) {
    if (p==start) return true;
    const char *prev = p-1;
    while (prev>start && *prev==' ') prev--;
    if (*prev == 'e' || *prev == 'E')
        return prev>start && (isdigit((unsigned char)prev[-1]) || prev[-1]=='.') &&
               p+1<end && isdigit((unsigned char)p[1]);
    return strchr("+-*/^=(,",*prev)!=NULL;
}

static int parse_math(const char *start,const char *end,bool small,int depth);

static int structured_operand(const char *start,const char *end,bool small,int depth) {
    while (start<end && *start==' ') start++;
    while (start<end && end[-1]==' ') end--;
    if (editing && start==end) {
        int half = half_height(small);
        return item((Layout){.kind=Placeholder,.box={char_width(small),half,half},
                              .start=start,.end=end});
    }
    if ((!editing || !large) && start<end && *start=='(' && closing(start,end)==end-1) {
        start++; end--;
    }
    return parse_math(start,end,small,depth);
}

static int parse_span(const char *start,const char *end,bool small,int depth) {
    while (start<end && *start==' ') start++;
    while (start<end && end[-1]==' ') end--;
    if (overflow || depth>20 || start==end) return leaf(start,(int)(end-start),0,small);
    const char *level1 = NULL, *level2 = NULL, *power = NULL;
    int nesting = 0;
    for (const char *p=start;p<end;p++) {
        if (end-p >= 3 && !memcmp(p, "+/-", 3)) { p += 2; continue; }
        if (*p=='{' || *p=='[') { nesting++; continue; }
        if (*p=='}' || *p==']') { nesting--; continue; }
        if (*p=='(') { nesting++; continue; }
        if (*p==')') { nesting--; continue; }
        if (nesting) continue;
        if ((*p=='+' || *p=='-') && !unary_mark(start,p,end)) {
            if (!level1 || (*level1!='=' && *level1!=MathApprox)) level1=p;
        } else if (*p=='=' || *p==MathApprox) level1=p;
        else if (*p=='*' || *p=='/') level2=p;
        else if (*p=='^' && !power && !level1 && !level2) power=p;
    }
    if (level1 || level2 || power) {
        const char *op = level1 ? level1 : level2 ? level2 : power;
        if (*op=='/') {
            int a = structured_operand(start,op,small,depth+1);
            int b = structured_operand(op+1,end,small,depth+1);
            return join(Fraction,a,b);
        }
        if (*op=='^') {
            int a = parse_math(start,op,small,depth+1);
            int b = structured_operand(op+1,end,true,depth+1);
            return join(Raised,a,b);
        }
        int a = parse_math(start,op,small,depth+1);
        int b = parse_math(op+1,end,small,depth+1);
        if (*op=='*' && ((end-op>5 && !strncmp(op+1,"sqrt(",5)) ||
                         (end-op==3 && !strncmp(op+1,"pi",2)))) return join(Adjacent,a,b);
        int symbol = leaf(NULL,0,*op=='*'?MathMultiply:*op,small);
        return join(Adjacent,join(Adjacent,a,symbol),b);
    }
    if (end-start >= 3 && !memcmp(start, "+/-", 3)) {
        int sign = leaf(start,3,0,small);
        return join(Adjacent,sign,parse_math(start+3,end,small,depth+1));
    }
    for (const char *p=start;p<end;p++) {
        if (*p!='(') continue;
        const char *close = closing(p,end);
        if (!close) break;
        bool root = p-start>=4 && !strncmp(p-4,"sqrt",4);
        const char *prefix_end = root ? p-4 : p;
        int child = parse_math(p+1,close,small,depth+1);
        int group = join(root?Radical:Parentheses,child,0);
        if (group) {
            layouts[group].small = small;
            layouts[group].start = prefix_end;
            layouts[group].end = close+1;
        }
        if (prefix_end>start) {
            int prefix = parse_math(start,prefix_end,small,depth+1);
            group = join(Adjacent,prefix,group);
        }
        const char *after = close+1;
        if (end-after >= 4 && after[0] == '_' && after[1] == '{') {
            const char *sub_end = memchr(after+2, '}', (size_t)(end-after-2));
            if (sub_end) {
                int sub = leaf(after+2,(int)(sub_end-after-2),0,true);
                group = join(Lowered,group,sub);
                after = sub_end+1;
            }
        }
        if (after<end) {
            int suffix = parse_math(after,end,small,depth+1);
            group = join(Adjacent,group,suffix);
        }
        return group;
    }
    for (const char *p=start+1;p+2<end;p++) {
        if (*p != '_' || p[1] != '{') continue;
        const char *close = memchr(p+2, '}', (size_t)(end-p-2));
        if (!close) break;
        int base = parse_math(start,p,small,depth+1);
        int sub = leaf(p+2,(int)(close-p-2),0,true);
        int value = join(Lowered,base,sub);
        if (close+1<end) value=join(Adjacent,value,parse_math(close+1,end,small,depth+1));
        return value;
    }
    for (const char *p=start;p+1<end;p++) {
        if (p[0]!='p' || p[1]!='i') continue;
        if (p>start && isalpha((unsigned char)p[-1])) continue;
        if (p+2<end && isalpha((unsigned char)p[2])) continue;
        int value = leaf(NULL,0,MathPi,small);
        if (p>start) value=join(Adjacent,parse_math(start,p,small,depth+1),value);
        if (p+2<end) value=join(Adjacent,value,parse_math(p+2,end,small,depth+1));
        return value;
    }
    return leaf(start,(int)(end-start),0,small);
}

static int parse_math(const char *start,const char *end,bool small,int depth) {
    int result = parse_span(start,end,small,depth);
    if (result) {
        layouts[result].start = start;
        layouts[result].end = end;
    }
    return result;
}

static int prepare(const char *text,int width,bool big,bool draft) {
    count=0;
    large=big;
    editing=draft;
    overflow=false;
    int root = parse_math(text,text+strlen(text),false,0);
    if (overflow || !root || layouts[root].box.width>width ||
        layouts[root].box.above+layouts[root].box.below>68) {
        count=0;
        int maxlen=width/char_width(false), length=(int)strlen(text);
        if (length>maxlen) length=maxlen;
        root=leaf(text,length,0,false);
    }
    return root;
}

MathBox measure_math(const char *text,int width) {
    return layouts[prepare(text,width,false,false)].box;
}

MathBox measure_calculation(const char *text,int width) {
    return layouts[prepare(text,width,true,false)].box;
}

MathBox measure_math_input(const char *text,int width,bool big) {
    return layouts[prepare(text,width,big,true)].box;
}

static void paint(int id,int x,int mid,const MathCanvas *c,int depth) {
    if (!id) return;
    const Layout *l=&layouts[id], *a=&layouts[l->a], *b=&layouts[l->b];
    if (cursor && l->start && l->end && cursor >= l->start && cursor <= l->end && depth >= caret_depth) {
        int offset = cursor == l->end && l->kind != Placeholder ? l->box.width : 0;
        bool match = cursor == l->start || cursor == l->end;
        if (l->kind == Text && l->text && cursor >= l->text && cursor <= l->text + l->length) {
            offset = (int)(cursor - l->text) * char_width(l->small);
            match = true;
        }
        if (match) {
            caret = (MathCaret){x+offset,mid-l->box.above,l->box.above+l->box.below};
            caret_depth = depth;
            if (l->kind == Raised && b->kind == Parentheses && cursor == b->end) {
                caret = (MathCaret){x+offset,mid-a->box.above,a->box.above+a->box.below};
                caret_depth = depth+2;
            }
        }
    }
    switch (l->kind) {
        case Text: {
            char text[LayoutChars+1];
            if (l->single) { text[0]=l->single; text[1]=0; }
            else {
                int length=l->length<LayoutChars?l->length:LayoutChars;
                memcpy(text,l->text,(size_t)length);
                text[length]=0;
            }
            c->text(x,mid-l->box.above,text,c->ink,c->paper,l->small);
            break;
        }
        case Placeholder:
            c->rect(x+1,mid-l->box.above+3,l->box.width-2,l->box.above+l->box.below-6,c->placeholder);
            break;
        case Adjacent:
            paint(l->a,x,mid,c,depth+1);
            paint(l->b,x+a->box.width,mid,c,depth+1);
            break;
        case Fraction: {
            int margin = large ? 2 : 0;
            c->rect(x+margin,mid,l->box.width-2*margin,1,c->ink);
            paint(l->a,x+(l->box.width-a->box.width)/2,mid-a->box.below-2,c,depth+1);
            paint(l->b,x+(l->box.width-b->box.width)/2,mid+b->box.above+2+large,c,depth+1);
            break;
        }
        case Raised:
            paint(l->a,x,mid,c,depth+1);
            paint(l->b,x+a->box.width+1,mid-a->box.above-b->box.below+script_overlap(),c,depth+1);
            break;
        case Lowered:
            paint(l->a,x,mid,c,depth+1);
            paint(l->b,x+a->box.width+1,mid+a->box.below+b->box.above-5,c,depth+1);
            break;
        case Radical: {
            int top=mid-a->box.above-2, bottom=mid+max(a->box.below-3,2);
            c->rect(x+1,mid+1,2,1,c->ink);
            for (int y=mid+1;y<=bottom;y++) c->rect(x+3+(y-mid-1)/2,y,1,1,c->ink);
            for (int y=top;y<=bottom;y++) c->rect(x+5+(bottom-y)*5/(bottom-top),y,1,1,c->ink);
            c->rect(x+10,top,l->box.width-10,1,c->ink);
            paint(l->a,x+12,mid,c,depth+1);
            break;
        }
        case Parentheses: {
            int width = parenthesis_width(l->small);
            int top = mid-l->box.above+1, height = l->box.above+l->box.below-2;
            c->parenthesis(x,top,width,height,false,c->ink,c->paper);
            c->parenthesis(x+l->box.width-width,top,width,height,true,c->ink,c->paper);
            paint(l->a,x+width,mid,c,depth+1);
            break;
        }
    }
}

void paint_math(const char *text,int width,int x,int mid,const MathCanvas *canvas) {
    paint(prepare(text,width,false,false),x,mid,canvas,0);
}

void paint_calculation(const char *text,int width,int x,int mid,const MathCanvas *canvas) {
    paint(prepare(text,width,true,false),x,mid,canvas,0);
}

MathCaret paint_math_input(const char *text,int width,int x,int mid,const MathCanvas *canvas,
                           int position,bool big) {
    int id = prepare(text,width,big,true);
    MathBox box = layouts[id].box;
    caret = (MathCaret){x+box.width,mid-box.above,box.above+box.below};
    caret_depth = -1;
    cursor = text+position;
    paint(id,x,mid,canvas,0);
    cursor = NULL;
    return caret;
}
