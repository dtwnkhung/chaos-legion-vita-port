// Reuse established platform/D3D fixtures without running the full unit suite.
#define main cl_existing_test_suite_main
#include "test_decomp.cpp"
#undef main
#include "cl_draw_bounds.h"
#include "cl_resolve_miss.h"

namespace {
int bounds_up_calls=0, bounds_dip_calls=0;
int32_t CL_STDCALL checked_up(void* dev,uint32_t type,uint32_t primitives,const void* data,uint32_t stride) {
  uint32_t count=0;
  assert(cl_decomp::CL_DrawVertexCount(type,primitives,&count));
  assert(data && stride && uint64_t(count)*stride <= sizeof(cl_globals::g_D3DTLScratch));
  // Converted UP stream must remain inside the allocated TL scratch.
  const uintptr_t start=reinterpret_cast<uintptr_t>(data);
  const uintptr_t scratch=reinterpret_cast<uintptr_t>(cl_globals::g_D3DTLScratch);
  if (start >= scratch && start < scratch+sizeof(cl_globals::g_D3DTLScratch))
    assert(uint64_t(start-scratch)+uint64_t(count)*stride <= sizeof(cl_globals::g_D3DTLScratch));
  ++bounds_up_calls;
  return cl_decomp::mock_dev_draw_up(dev,type,primitives,data,stride);
}
uint32_t checked_stride=0, checked_base=0;
int32_t CL_STDCALL checked_stream(void* dev,uint32_t stream,void* vb,uint32_t stride) {
  checked_stride=stride;
  return cl_decomp::mock_dev_set_stream(dev,stream,vb,stride);
}
int32_t CL_STDCALL checked_indices(void* dev,void* ib,uint32_t base) {
  checked_base=base;
  return cl_decomp::mock_dev_set_indices(dev,ib,base);
}
int32_t CL_STDCALL checked_dip(void* dev,uint32_t type,uint32_t min,uint32_t verts,uint32_t start,uint32_t primitives) {
  using namespace cl_decomp;
  const auto* vb=static_cast<MockBufferObj*>(g_mock_last_stream_vb);
  const auto* ib=static_cast<MockBufferObj*>(g_mock_last_ib);
  assert(vb && ib);
  assert(CL_DrawIndexBounds(reinterpret_cast<const uint16_t*>(ib->data.data()),ib->data.size(),
                            vb->data.size(),checked_stride,type,primitives,start,checked_base));
  ++bounds_dip_calls;
  return mock_dev_draw_dip(dev,type,min,verts,start,primitives);
}
}
int main() {
  using namespace cl_decomp;
  cl_plat_d3d_create(cl_globals::g_MainFrameworkBuf,nullptr);
  g_mock_dev_vtbl[72]=reinterpret_cast<void*>(&checked_up);
  g_mock_dev_vtbl[71]=reinterpret_cast<void*>(&checked_dip);
  g_mock_dev_vtbl[83]=reinterpret_cast<void*>(&checked_stream);
  g_mock_dev_vtbl[85]=reinterpret_cast<void*>(&checked_indices);
  g_mock_tex_enable=true;
  assert(CL_GetFileSize("BG\\ST03.PAC") != 0xffffffffU); // No silent asset skip.
  assert(CL_MainGameInit() == 1);
  CL_D3D_InitShaders();
  CL_DrawQueues_AllocAll();
  CL_NewGame_InitSaveParams(0);
  auto* mc=reinterpret_cast<uint8_t*>(cl_globals::g_MissionConfigWork);
  mc[0x10]=3;
  mc[0x06]=0; mc[0x07]=6; mc[0x12]=0x7f; mc[0x13]=100;
  const uint16_t hp=200;
  memcpy(mc+0x58,&hp,2); memcpy(mc+0x5a,&hp,2); memcpy(mc+0x1a,&hp,2);
  for (int i=0;i<4;++i) cl_globals::g_PadStickAngle[i]=-1;
  for (int i=0;i<8;++i) cl_globals::g_PadAxisRaw[i]=0x80;
  for (int i=0;i<3;++i) CL_Combat_InitArenaState();
  for (int i=0;i<80;++i) {
    CL_SelectRenderCmdPtr(); CL_ClearDrawQueuesFront();
    cl_globals::g_PadBtnTrigArr[0]=(i<20) ? 0x800U : 0U;
    CL_Combat_UpdateActive();
  }
  assert(bounds_dip_calls>0);
  const auto* player=reinterpret_cast<const uint8_t*>(cl_globals::g_Player0Buf);
  const auto* camera=cl_ptr32_decode<uint8_t>(cl_globals::g_ActiveCameraPtr);
  assert(camera);
  const auto* matrix=reinterpret_cast<const float*>(camera+0xf0);
  const auto* position=reinterpret_cast<const float*>(player+0x750);
  g_mock_up_log.clear(); g_mock_record_up=true;
  cl_globals::g_D3DRenderPrimitiveReady=1;
  for (int rows : {12,16}) {
    const int cols=3;
    std::vector<float> positions(rows*cols*4,0);
    for (int c=0;c<cols;++c) for (int r=0;r<rows;++r) {
      const float angle=6.2831853f*r/rows;
      float* p=positions.data()+(c*rows+r)*4;
      p[0]=position[0]+cosf(angle)*(3+c*1.5f);
      p[1]=position[1]-5-c*0.5f;
      p[2]=position[2]+sinf(angle)*(3+c*1.5f); p[3]=1;
    }
    assert(rows*cols <= 512);
    assert(rows*(cols*2-2)*3 <= 2048);
    const int32_t alpha=0x1000;
    CL_Fx_DrawGridMeshAlpha0048bcc0(0,matrix,positions.data(),nullptr,nullptr,&alpha,rows,cols,1);
  }
  assert(g_mock_up_log.size()==2);
  for (const auto& draw:g_mock_up_log) {
    assert(draw.all_finite && draw.prim_type==4 && draw.stride==32);
    assert(draw.prim_count*3 <= 192);
  }
  uint32_t count=0;
  assert(!CL_DrawVertexCount(4,UINT32_MAX,&count));
  const uint16_t invalid[]={0,1,3};
  assert(!CL_DrawIndexBounds(invalid,sizeof(invalid),3*32,32,4,1,0,0));
  assert(CL_Append2DBatchFits(4092,3,4095));
  assert(!CL_Append2DBatchFits(4092,6,4095));
  assert(CL_ResolveMissCount()==0);
  printf("ST03 assets + checked draws PASS: DIP=%d UP=%d grid_draws=%zu (12x3,16x3), batch/overflow/index rejection PASS\n",
         bounds_dip_calls,bounds_up_calls,g_mock_up_log.size());
}
