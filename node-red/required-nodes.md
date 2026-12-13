# Required Node-RED nodes

The flow in [`flows.json`](flows.json) needs two extra packages in addition to
Node-RED's built-in `function`, `inject`, `switch` and `change` nodes.

| Package | Nodes used in the flow | Purpose |
| --- | --- | --- |
| [`@flowfuse/node-red-dashboard`](https://flows.nodered.org/node/@flowfuse/node-red-dashboard) (Dashboard 2) | `ui-base`, `ui-theme`, `ui-page`, `ui-group`, `ui-template`, `ui-chart` | Dashboard pages, sensor panels and history charts |
| [`node-red-node-serialport`](https://flows.nodered.org/node/node-red-node-serialport) | `serial in`, `serial out`, `serial-port` | Reads sensor JSON from the Arduino and sends the timer to its LCD |

Dashboard 2 is a different package from the older `node-red-dashboard`
(version 1). Install Dashboard 2 only; don't install both.

## Install from the Node-RED editor

1. Open the editor, usually <http://localhost:1880>.
2. Open the menu (☰) and choose **Manage palette**.
3. Open the **Install** tab.
4. Search for each package name above and click **Install**.

## Install from the command line

Run this command from your Node-RED user directory, then restart Node-RED.

```powershell
cd $env:USERPROFILE\.node-red
npm install @flowfuse/node-red-dashboard node-red-node-serialport
```

To install only one package, list just that one, for example:

```powershell
npm install node-red-node-serialport
```

Once Node-RED restarts, import or open the flow. Find the dashboard at
<http://localhost:1880/dashboard>.
