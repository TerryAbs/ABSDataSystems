import * as fs from 'fs';
import * as path from 'path';
import * as vscode from 'vscode';

// The C# debug adapter is bundled in the extension's adapter/ folder (see the
// "bundle-adapter" script in package.json) and spawned over stdin/stdout.
// A launch configuration with "debugServer" never reaches this factory: VS Code
// connects to the running adapter itself.

export function activate(context: vscode.ExtensionContext) {
  context.subscriptions.push(
    vscode.debug.registerDebugConfigurationProvider('w65c02', new W65C02ConfigProvider()),
    vscode.debug.registerDebugAdapterDescriptorFactory('w65c02', new W65C02AdapterFactory(context))
  );
}

class W65C02AdapterFactory implements vscode.DebugAdapterDescriptorFactory {
  constructor(private readonly context: vscode.ExtensionContext) {}

  createDebugAdapterDescriptor(session: vscode.DebugSession): vscode.DebugAdapterDescriptor {
    const exe: string =
      session.configuration.adapterPath ||
      this.context.asAbsolutePath(path.join('adapter', 'W65C02DebugAdapter.exe'));
    if (!fs.existsSync(exe)) {
      throw new Error(`W65C02 debug adapter not found: ${exe}`);
    }
    return new vscode.DebugAdapterExecutable(exe);
  }
}

class W65C02ConfigProvider implements vscode.DebugConfigurationProvider {
  resolveDebugConfiguration(
    folder: vscode.WorkspaceFolder | undefined,
    config: vscode.DebugConfiguration
  ): vscode.ProviderResult<vscode.DebugConfiguration> {
    // Fill in sensible defaults if the user launches with an empty config
    if (!config.type && !config.request) {
      config.type = 'w65c02';
      config.request = 'launch';
      config.name = 'Debug on hardware';
    }
    if (!config.listing) {
      vscode.window.showErrorMessage(
        "W65C02 debug: no 'listing' file specified in launch.json — breakpoints and stepping need it to map source lines to addresses."
      );
      return undefined;
    }
    return config;
  }
}

export function deactivate() {
  // no-op
}
