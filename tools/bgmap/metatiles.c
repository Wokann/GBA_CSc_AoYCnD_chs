/* Convert freshly generated ordinary BG maps to 16x16 metatiles and back.
 * No ROM, tile data, numbering template or game-specific paths are read. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static void fail(const char *message)
{
    fprintf(stderr,"gbameta: %s\n",message); exit(1);
}

static uint16_t *read_words(const char *path,size_t *count)
{
    FILE *f=fopen(path,"rb");
    long bytes;
    size_t i;
    uint16_t *words;
    if(!f) {fprintf(stderr,"gbameta: cannot open %s\n",path);exit(1);}
    if(fseek(f,0,SEEK_END) || (bytes=ftell(f))<=0 || bytes%2
        || bytes>32*1024*1024 || fseek(f,0,SEEK_SET)) fail("invalid word-array size");
    *count=(size_t)bytes/2;
    words=malloc(*count*sizeof(*words));
    if(!words) fail("out of memory");
    for(i=0;i<*count;i++) {
        int lo=fgetc(f),hi=fgetc(f);
        if(lo<0 || hi<0) fail("short input read");
        words[i]=(uint16_t)(lo|(unsigned)hi<<8);
    }
    if(fclose(f)) fail("cannot close input");
    return words;
}

static void write_words(const char *path,const uint16_t *words,size_t count)
{
    FILE *f=fopen(path,"wb");
    size_t i;
    if(!f) {fprintf(stderr,"gbameta: cannot write %s\n",path);exit(1);}
    for(i=0;i<count;i++)
        if(fputc(words[i]&255,f)==EOF || fputc(words[i]>>8,f)==EOF)
            fail("short output write");
    if(fclose(f)) fail("cannot close output");
}
/* The extra sheet after the last screen holds common fills and unused art. */
struct Cell {
    uint16_t entry[4];
    uint16_t attribute;
    int present;
    unsigned preferred;
};

static unsigned decimal(const char *s)
{
    char *end;
    unsigned long v;
    if (!s || *s<'0' || *s>'9') fail("missing layout field");
    v=strtoul(s,&end,10);
    if (*end || v>65535) fail("invalid layout field");
    return (unsigned)v;
}

static unsigned field(void)
{
    return decimal(strtok(NULL," \t\r\n"));
}

static void read_attributes(const char *path, struct Cell *cells, unsigned w, unsigned h, unsigned frames)
{
    FILE *file=fopen(path,"r");
    char line[256];
    if (!file) fail("cannot read attributes");
    while (fgets(line,sizeof(line),file)) {
        char *s, *end;
        unsigned frame,x,y,width,height;
        unsigned long value;
        if (!strchr(line,'\n') && !feof(file)) fail("attribute line too long");
        line[strcspn(line,"#")]=0;
        s=strtok(line," \t\r\n");
        if (!s) continue;
        frame=decimal(s); x=field(); y=field(); width=field(); height=field();
        s=strtok(NULL," \t\r\n");
        if (!s || strtok(NULL," \t\r\n")) fail("expected screen x y width height attribute");
        value=strtoul(s,&end,0);
        if (*end || value>65535 || frame>frames || !width || !height || x+width>w || y+height>h)
            fail("invalid attribute rectangle");
        for (unsigned j=0;j<height;j++)
            for (unsigned i=0;i<width;i++)
                cells[((size_t)frame*h+y+j)*w+x+i].attribute=(uint16_t)value;
    }
    if (ferror(file) || fclose(file)) fail("error reading attributes");
}


/* Preserve the ordered sheet. A changed instance of a shared cell may need
 * a new entry, even when just the attribute differs. */
static unsigned hash_record(const uint16_t *entry,uint16_t attribute)
{
    unsigned i,h=2166136261U;
    for(i=0;i<4;i++) {h^=entry[i];h*=16777619U;}
    h^=attribute;return h*16777619U;
}

static unsigned insert_cell(const struct Cell *cell,struct Cell *sheet,unsigned *used,
                            unsigned *slots,int pack)
{
    unsigned slot=hash_record(cell->entry,cell->attribute)&131071;
    if (!cell->present) fail("missing cell in layout");
    if (!pack && cell->preferred) {
        unsigned id = cell->preferred - 1;
        if (sheet[id].attribute == cell->attribute &&
            !memcmp(sheet[id].entry, cell->entry, sizeof(cell->entry))) return id;
    }
    while (slots[slot]) {
        unsigned id=slots[slot]-1;
        if (sheet[id].attribute==cell->attribute &&
            !memcmp(sheet[id].entry,cell->entry,sizeof(cell->entry))) {
            if (!pack) return id;
            break;
        }
        slot=(slot+1)&131071;
    }
    if (*used==65536) fail("metatile table full");
    if (!slots[slot]) slots[slot]=*used+1;
    sheet[*used]=*cell;
    return (*used)++;
}

int buildMetatiles(int argc,char **argv)
{
    FILE *layout;
    char line[512],*op;
    size_t total,inputCount=0,at=0,i;
    uint16_t *screen,*metas,*input=NULL;
    unsigned width,height,frames,used=0;
    struct Cell *cells,*sheet;
    unsigned *slots;
    int arg;
    if (argc<11) fail("compose layout attributes out.attributes out.metatiles out.screens width height frames map ...");
    width=decimal(argv[7]);
    height=decimal(argv[8]);
    frames=decimal(argv[9]);
    if (!width || !height || !frames || width>256 || height>256 || frames>4096 ||
        (size_t)width*height*frames>1048576) fail("invalid screen dimensions");
    total=(size_t)width*height*frames;
    for (arg=10;arg<argc;arg++) {
        size_t n;
        uint16_t *part=read_words(argv[arg],&n);
        if (n%4 || inputCount+n>4*(2*total+width*height)) fail("invalid strip length");
        input=realloc(input,(inputCount+n)*sizeof(*input));
        if (!input) fail("out of memory");
        memcpy(input+inputCount,part,n*sizeof(*input));
        inputCount+=n;
        free(part);
    }
    layout=fopen(argv[2],"r");
    if (!layout) fail("cannot read layout");
    cells=calloc(total+width*height,sizeof(*cells));
    sheet=calloc(65536,sizeof(*sheet));
    screen=malloc(total*sizeof(*screen));
    metas=malloc(65536*4*sizeof(*metas));
    slots=calloc(131072,sizeof(*slots));
    if (!cells || !sheet || !screen || !metas || !slots) fail("out of memory");
    read_attributes(argv[3],cells,width,height,frames);
    while (fgets(line,sizeof(line),layout)) {
        unsigned f,x,y,n,j;
        if (!strchr(line,'\n') && !feof(layout)) fail("layout line too long");
        line[strcspn(line,"#")]=0;
        op=strtok(line," \t\r\n");
        if (!op) continue;
        if (!strcmp(op,"prefer")) {
            struct Cell *pair[2];
            for (unsigned k=0;k<2;k++) {
                f=field(); x=field(); y=field();
                if (f>frames || x>=width || y>=height) fail("invalid preferred cell");
                pair[k]=cells+((size_t)f*height+y)*width+x;
            }
            if (!pair[1]->preferred) fail("preferred cell not packed");
            pair[0]->preferred=pair[1]->preferred;
        } else if (!strcmp(op,"fill")) {
            unsigned first=field(),last=field(),index=field();
            if (first>last || last>=frames || index>=width*height || !cells[total+index].present)
                fail("invalid fill source or range");
            for (i=(size_t)first*width*height;i<(size_t)(last+1)*width*height;i++) {
                if (cells[i].present) fail("overlapping fill");
                memcpy(cells[i].entry,cells[total+index].entry,sizeof(cells[i].entry));
                cells[i].present=1;
            }
        } else {
            unsigned h,dy;
            int check=!strcmp(op,"check");
            int row=check || !strcmp(op,"row");
            if (!row && strcmp(op,"pack")) fail("unknown layout command");
            f=field(); x=field(); y=field(); n=field();
            h=field();
            if (f>frames || x+n>width || !n || !h || y+h>height) fail("invalid row");
            if (row && at+4*n*h>inputCount) fail("not enough strip data");
            for (dy=0;dy<h;dy++) {
                i=((size_t)f*height+y+dy)*width+x;
                for (j=0;j<n;j++) {
                    struct Cell *c=&cells[i+j];
                    if (row) {
                        if (check) {
                            if (!c->present || c->entry[0]!=input[at+2*j] ||
                                c->entry[1]!=input[at+2*j+1] ||
                                c->entry[2]!=input[at+2*n+2*j] ||
                                c->entry[3]!=input[at+2*n+2*j+1])
                                fail("alternate graphics need a different shared map");
                            continue;
                        }
                        if (c->present) fail("overlapping rows");
                        c->present=1;
                        c->entry[0]=input[at+2*j];
                        c->entry[1]=input[at+2*j+1];
                        c->entry[2]=input[at+2*n+2*j];
                        c->entry[3]=input[at+2*n+2*j+1];
                    } else {
                        c->preferred=insert_cell(c,sheet,&used,slots,1)+1;
                    }
                }
                if (row) at+=4*n;
            }
        }
        if (strtok(NULL," \t\r\n")) fail("unexpected layout field");
    }
    if (ferror(layout) || at!=inputCount) fail("incomplete layout");
    fclose(layout);
    for (i=0;i<total;i++) screen[i]=(uint16_t)insert_cell(cells+i,sheet,&used,slots,0);
    if (used%2) used++;
    for (i=0;i<used;i++) memcpy(metas+4*i,sheet[i].entry,sizeof(sheet[i].entry));
    uint16_t *attrs = malloc(used * sizeof(*attrs));
    if (!attrs) fail("out of memory");
    for (i=0;i<used;i++) attrs[i]=sheet[i].attribute;
    write_words(argv[4],attrs,used);
    free(attrs);
    write_words(argv[5],metas,4*used);
    write_words(argv[6],screen,total);
    printf("screens=%u metatiles=%u regenerated_cells=%lu\n",frames,used,(unsigned long)total);
    free(input); free(metas); free(screen); free(cells); free(sheet); free(slots);
    return 0;
}

