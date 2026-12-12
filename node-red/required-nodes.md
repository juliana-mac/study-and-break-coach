# Required Node-RED nodes

The flow in [`flows.json`](flows.json) uses these extra node packages on top of
the nodes that come with Node-RED (`function`, `inject`, `switch`, `change`).

| Package | Nodes used in the flow | Purpose |
| --- | --- | --- |
| [`@flowfuse/node-red-dashboard`](https://flows.nodered.org/node/@flowfuse/node-red-dashboard) (Dashboard 2) | `ui-base`, `ui-theme`, `ui-page`, `ui-group`, `ui-template`, `ui-chart` | Dashboard pages, sensor panels and history charts |
| [`node-red-node-serialport`](https://flows.nodered.org/node/node-red-node-serialport) | `serial in`, `serial out`, `serial-port` | Reads sensor JSON from the Arduino and sends the timer to its LCD |
| [`node-red-node-smooth`](https://flows.nodered.org/node/node-red-node-smooth) | `smooth` | Temperature average/minimum/maximum and brightness average over the last 10 valid readings |

Dashboard 2 is not the old `node-red-dashboard` (version 1) package. Do not
install both.

## Install from the Node-RED editor

1. Open the editor, usually <http://localhost:1880>.
2. Open the menu (☰) and choose **Manage palette**.
3. Open the **Install** tab.
4. Search for each package name above and click **Install**.

## Install from the command line

Run the command in your Node-RED user directory, then restart Node-RED.

```powershell
cd $env:USERPROFILE\.node-red
npm install @flowfuse/node-red-dashboard node-red-node-serialport node-red-node-smooth
```

To install only one package, list just that one, for example:

```powershell
npm install node-red-node-smooth
```

After restarting Node-RED, import or open the flow. The dashboard is at
<http://localhost:1880/dashboard>.
