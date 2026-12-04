#if !defined(_CS35L41_H_)
#define _CS35L41_H_

#pragma warning(disable:4200)  // suppress nameless struct/union warning
#pragma warning(disable:4201)  // suppress nameless struct/union warning
#pragma warning(disable:4214)  // suppress bit field types other than int warning
#include <initguid.h>
#include <wdm.h>

#pragma warning(default:4200)
#pragma warning(default:4201)
#pragma warning(default:4214)
#include <wdf.h>

#include <acpiioct.h>
#include <ntstrsafe.h>

#include "spb.h"
#include "registers.h"

//
// String definitions
//

#define DRIVERNAME                 "cs35l41.sys: "

#define CS35L41_POOL_TAG            (ULONG) '5101'

#define CS35L41_MAX_SETTINGS        64

#define CS35L41_MAX_INSTANCES       4

DEFINE_GUID(GUID_ORIENTATION_MONITOR_SERVICE,
	0x422bc88e, 0x1437, 0x44dd, 0x98, 0xa3, 0xb2, 0x48, 0x78, 0x14, 0x47, 0xb6);

typedef enum {
	ORIENTATION_PORTRAIT = 0,
	ORIENTATION_LANDSCAPE_90,
	ORIENTATION_PORTRAIT_REVERSED,
	ORIENTATION_LANDSCAPE_270,
} ORIENTATION_STATE;

typedef struct {
	ORIENTATION_STATE Orientation_state;
} OrientationState;

#define ORIENTATION_MONITOR_SERVICE CTL_CODE(0x1212, 0x122, METHOD_BUFFERED, FILE_ANY_ACCESS)

struct reg_sequence {
	UINT32 reg;
	UINT32 def;
};

enum cs_dsp_coeff_id {
	CSPL_COEFF_CSPL_COMMAND = 0,
	CSPL_COEFF_CSPL_STATE,
	CSPL_COEFF_CAL_R,
	CSPL_COEFF_CAL_AMBIENT,
	CSPL_COEFF_CAL_STATUS,
	CSPL_COEFF_CAL_CHECKSUM,
	CSPL_COEFF_CSPL_UPDATE_PARAMS,
	CSPL_COEFF_CH_BAL,
	CSPL_COEFF_HALO_STATE,
	CSPL_COEFF_COUNT
};

struct cs_dsp_coeff_offsets {
	INT32 offset[CSPL_COEFF_COUNT];
	INT32 type[CSPL_COEFF_COUNT];
};

struct cs_dsp_coeff_addrs {
	UINT32 addr[CSPL_COEFF_COUNT];
	BOOLEAN valid;
};

struct cs_dsp_alg_region {
	UINT32 alg;
	UINT32 ver;
	INT32 type;
	UINT32 base;
};

struct cs_dsp {
	struct cs_dsp_alg_region *alg_regions;
	UINT32 alg_regions_size;

	UINT32 fw_id;
	UINT32 fw_id_version;
	UINT32 fw_vendor_id;

	BOOLEAN booted;
	BOOLEAN running;

	struct cs_dsp_coeff_offsets coeff_offsets;
	struct cs_dsp_coeff_addrs coeff_addrs;
};

typedef struct _CS35L41_CONTEXT
{

	WDFDEVICE FxDevice;

	WDFINTERRUPT InterruptObject;

	SPB_CONTEXT I2CContext;

	BOOLEAN SetUID;
	INT32 UID;

	struct cs_dsp dsp;

	INT32 settings[CS35L41_MAX_SETTINGS];
	UINT32 settings_count;

	BOOLEAN DevicePoweredOn;

	BOOLEAN BoostRecoveryUsed;

	INT32 LastOrientation;
} CS35L41_CONTEXT, *PCS35L41_CONTEXT;

WDF_DECLARE_CONTEXT_TYPE_WITH_NAME(CS35L41_CONTEXT, GetDeviceContext)

//
// Function definitions
//

DRIVER_INITIALIZE DriverEntry;

EVT_WDF_DRIVER_UNLOAD Cs35l41DriverUnload;

EVT_WDF_DRIVER_DEVICE_ADD Cs35l41EvtDeviceAdd;

EVT_WDF_IO_QUEUE_IO_DEVICE_CONTROL Cs35l41EvtIoDeviceControl;

VOID Cs35l41ApplyOrientation(PCS35L41_CONTEXT pDevice);

extern PCS35L41_CONTEXT g_Devices[CS35L41_MAX_INSTANCES];
extern ULONG g_DeviceCount;

void udelay(ULONG usec);
void msleep(ULONG msec);

NTSTATUS cs35l41_reg_write(PCS35L41_CONTEXT pDevice, UINT32 reg, UINT32 data);
NTSTATUS cs35l41_reg_update_bits(PCS35L41_CONTEXT pDevice, UINT32 reg, UINT32 mask, UINT32 val);
NTSTATUS cs35l41_multi_reg_write(PCS35L41_CONTEXT pDevice, const struct reg_sequence *regs, UINT32 num_regs);
NTSTATUS cs35l41_reg_bulk_write(PCS35L41_CONTEXT pDevice, UINT32 reg, UINT8* data, UINT32 length);
NTSTATUS cs35l41_reg_read(_In_ PCS35L41_CONTEXT pDevice, UINT32 reg, UINT32* data);
NTSTATUS cs35l41_reg_bulk_read(_In_ PCS35L41_CONTEXT pDevice, UINT32 reg, UINT32* data, UINT32 length);
//
// Helper macros
//

#define DEBUG_LEVEL_ERROR   1
#define DEBUG_LEVEL_INFO    2
#define DEBUG_LEVEL_VERBOSE 3

#define DBG_INIT  1
#define DBG_PNP   2
#define DBG_IOCTL 4

#define Cs35l41Print(dbglevel, dbgcatagory, fmt, ...) {      							      \
	DbgPrintEx(DPFLTR_IHVDRIVER_ID, DPFLTR_ERROR_LEVEL, DRIVERNAME fmt, __VA_ARGS__); \
}

#endif

//DbgPrint(DRIVERNAME);
//DbgPrint(fmt, __VA_ARGS__);