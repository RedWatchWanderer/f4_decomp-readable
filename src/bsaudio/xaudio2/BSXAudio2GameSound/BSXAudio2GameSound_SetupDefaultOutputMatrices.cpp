#include <stddef.h>

struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager *, unsigned *);
void *MemoryManager_Allocate(HeapManager *, size_t, unsigned, bool);

enum SampleHeap { sampleHeap };
inline void *operator new[](size_t size, SampleHeap) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
typedef float Sample;
struct SampleSource {
  char metadata[16];
  unsigned uiOutputChannels;
};
struct SampleParameters;
extern SampleSource *BSXAudio2GameSound_pAudioImplementation;
extern Sample *pDefaultMonoOutputMatrix, *pDefaultStereoOutputMatrix;
extern const SampleParameters DefaultMonoOutputC, DefaultStereoOutputLeftC, DefaultStereoOutputRightC;
unsigned BSXAudio2Audio_QChannelMask(SampleSource *);
void MixToSpeakerConfig(const SampleParameters *, unsigned, Sample *);
struct ScratchSamples {
  Sample *pPtr;
};
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchSamples *, size_t, unsigned);
void MemoryManager_AutoScrapBuffer_dtor(ScratchSamples *);

void BSXAudio2GameSound_SetupDefaultOutputMatrices() {
  unsigned uichannels = BSXAudio2GameSound_pAudioImplementation->uiOutputChannels;
  pDefaultMonoOutputMatrix = new (sampleHeap) Sample[uichannels];
  pDefaultStereoOutputMatrix = new (sampleHeap) Sample[uichannels * 2];
  MixToSpeakerConfig(&DefaultMonoOutputC, BSXAudio2Audio_QChannelMask(BSXAudio2GameSound_pAudioImplementation), pDefaultMonoOutputMatrix);
  ScratchSamples buffer;
  MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, sizeof(Sample) * uichannels, 8);
  Sample *pfloats = buffer.pPtr;
  MixToSpeakerConfig(&DefaultStereoOutputLeftC, BSXAudio2Audio_QChannelMask(BSXAudio2GameSound_pAudioImplementation), buffer.pPtr);
  for (unsigned i = 0; i < uichannels; ++i)
    pDefaultStereoOutputMatrix[2 * i] = pfloats[i];
  MixToSpeakerConfig(&DefaultStereoOutputRightC, BSXAudio2Audio_QChannelMask(BSXAudio2GameSound_pAudioImplementation), pfloats);
  for (unsigned i = 0; i < uichannels; ++i)
    pDefaultStereoOutputMatrix[2 * i + 1] = pfloats[i];
  MemoryManager_AutoScrapBuffer_dtor(&buffer);
}
