#!/usr/bin/env python3
import sys
from pathlib import Path

expected = {
    'RFKILL': 'y', 'BT': 'y', 'BT_HCIUART': 'y', 'BT_QCA': 'y',
    'QCOM_IPA': 'm', 'RMNET': 'y', 'USB_DWC3': 'y',
    'USB_DWC3_GADGET': 'y', 'USB_DWC3_QCOM': 'y',
    'PHY_QCOM_USB_SNPS_FEMTO_V2': 'y', 'USB_GADGET': 'y',
    'USB_F_FS': 'y', 'ANDROID_BINDER_IPC': 'y', 'IPV6': 'y',
}
values = dict(line.split('=', 1) for line in Path(sys.argv[1]).read_text().splitlines()
              if line.startswith('CONFIG_') and '=' in line)
bad = []
for name, value in expected.items():
    actual = values.get('CONFIG_' + name, '<unset>')
    print(f'{name}: expected={value} actual={actual}')
    if actual != value:
        bad.append(name)
if bad:
    sys.exit(f'Kconfig mismatch: {", ".join(bad)}')
print(f'{len(expected)} critical symbols: PASS')
