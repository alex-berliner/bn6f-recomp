```c
#define GFX_QUEUE_CAPACITY    0x60
#define GFX_QUEUE_ENTRY_SIZE  0x14
#define COPY_TYPE_WORD        3

/* What the adapter needs: the new r3 and the operands that reproduce the flags the original leaves. */
typedef struct {
    u32 r3;
    u32 flag_a;
    u32 flag_b;
} GfxQueueResult;

/* Append a transfer request (source, destination, size, copy type) to the GFX transfer queue
 * unless the queue already holds GFX_QUEUE_CAPACITY entries. */
static GfxQueueResult queue_gfx_transfer(u32 src, u32 dest, u32 size, u32 copy_type) {
    GfxQueueResult out;
    s32 count = (s32)LD32(A_eGfxTransferQueueCount);

    if (count >= GFX_QUEUE_CAPACITY) {
        /* queue full: the original leaves r3 = &count and the flags of CMP count, 0x60 */
        out.r3 = A_eGfxTransferQueueCount;
        out.flag_a = (u32)count;
        out.flag_b = GFX_QUEUE_CAPACITY;
        return out;
    }

    ST32(A_eGfxTransferQueueCount, count + 1);
    u32 entry = A_fiveWordArr200B4B0 + (u32)count * GFX_QUEUE_ENTRY_SIZE;
    u32 control = LD32(A_dword_8000AFC + copy_type * 4);
    ST32(entry + 0x00, src);
    ST32(entry + 0x04, dest);
    ST32(entry + 0x08, size);
    ST32(entry + 0x10, copy_type);
    ST32(entry + 0x0C, control);

    /* the last flag-setting instruction is LSL copy_type, #2: N/Z from the result, C clear */
    out.r3 = control;
    out.flag_a = 0;
    out.flag_b = 0 - (copy_type << 2);
    return out;
}

/* QueueWordAlignedGFXTransfer(r0 = source, r1 = destination, r2 = size) -> r3, flags */
Next QueueWordAlignedGFXTransfer(void) {
    GfxQueueResult result = queue_gfx_transfer(R0, R1, R2, COPY_TYPE_WORD);
    R3 = result.r3;
    SET_FLAGS_CMP(result.flag_a, result.flag_b);
    RETURN_TO_CALLER();
}
```
