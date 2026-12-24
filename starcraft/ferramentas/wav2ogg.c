/* wav2ogg: WAV PCM (8/16 bits, 1-2 canais, qualquer taxa) -> Ogg Vorbis. Uso: wav2ogg q entrada.wav saida.ogg
   Retorna 2 se o WAV não for PCM (o chamador copia o original). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <vorbis/vorbisenc.h>
static unsigned le32(unsigned char*p){return p[0]|p[1]<<8|p[2]<<16|(unsigned)p[3]<<24;}
static unsigned le16(unsigned char*p){return p[0]|p[1]<<8;}
int main(int argc,char**argv){
  if(argc<4)return 1; float q=atof(argv[1]);
  FILE*f=fopen(argv[2],"rb"); if(!f)return 1;
  fseek(f,0,SEEK_END); long n=ftell(f); rewind(f); unsigned char*b=malloc(n); if(fread(b,1,n,f)!=(size_t)n)return 1; fclose(f);
  if(n<12||memcmp(b,"RIFF",4)||memcmp(b+8,"WAVE",4))return 2;
  long p=12; int fmt=0,ch=0,bits=0; unsigned rate=0; unsigned char*data=0; unsigned dlen=0;
  while(p+8<=n){unsigned sz=le32(b+p+4); if(!memcmp(b+p,"fmt ",4)){fmt=le16(b+p+8);ch=le16(b+p+10);rate=le32(b+p+12);bits=le16(b+p+22);}
    else if(!memcmp(b+p,"data",4)){data=b+p+8; dlen=sz; if(p+8+dlen>n)dlen=n-p-8; break;} p+=8+sz+(sz&1);}
  if(fmt!=1||!data||(bits!=8&&bits!=16)||ch<1||ch>2||!rate)return 2;
  vorbis_info vi; vorbis_info_init(&vi); if(vorbis_encode_init_vbr(&vi,ch,rate,q))return 2;
  vorbis_comment vc; vorbis_comment_init(&vc); vorbis_dsp_state vd; vorbis_block vb; vorbis_analysis_init(&vd,&vi); vorbis_block_init(&vd,&vb);
  ogg_stream_state os; srand(time(0)); ogg_stream_init(&os,rand()); ogg_packet h,hc,hcode; ogg_page og;
  FILE*o=fopen(argv[3],"wb"); if(!o)return 1;
  vorbis_analysis_headerout(&vd,&vc,&h,&hc,&hcode); ogg_stream_packetin(&os,&h);ogg_stream_packetin(&os,&hc);ogg_stream_packetin(&os,&hcode);
  while(ogg_stream_flush(&os,&og)){fwrite(og.header,1,og.header_len,o);fwrite(og.body,1,og.body_len,o);}
  long frames=dlen/(ch*(bits/8)),i=0; int eos=0;
  while(!eos){ long k=frames-i; if(k>1024)k=1024;
    if(k<=0)vorbis_analysis_wrote(&vd,0); else { float**buf=vorbis_analysis_buffer(&vd,k);
      for(long j=0;j<k;j++)for(int c=0;c<ch;c++){ long idx=(i+j)*ch+c; buf[c][j]= bits==16 ? (short)le16(data+idx*2)/32768.f : (data[idx]-128)/128.f; }
      vorbis_analysis_wrote(&vd,k); i+=k; }
    while(vorbis_analysis_blockout(&vd,&vb)==1){ vorbis_analysis(&vb,0); vorbis_bitrate_addblock(&vb); ogg_packet op;
      while(vorbis_bitrate_flushpacket(&vd,&op)){ ogg_stream_packetin(&os,&op);
        while(!eos&&ogg_stream_pageout(&os,&og)){fwrite(og.header,1,og.header_len,o);fwrite(og.body,1,og.body_len,o); if(ogg_page_eos(&og))eos=1;}}}}
  fclose(o); return 0; }
