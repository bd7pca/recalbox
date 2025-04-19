/**
 * @author Pit64
 */
export enum Actions {
   configurationChanged = 'configurationchanged',
   systemBrowsing = 'systembrowsing',
   gamelistBrowsing = 'gamelistbrowsing',
   runGame = 'rungame',
   endGame = 'endgame',
   runDemo = 'rundemo',
   endDemo = 'enddemo',
   sleep = 'sleep',
   start = 'start',
   stop = 'stop',
   shutdown = 'shutdown',
   reboot = 'reboot',
   wakeup = 'wakeup',
   quit = 'quit',
   relaunch = 'relaunch',
   scrapStart = 'scrapstart',
   scrapStop = 'scrapstop',
   scrapGame = 'scrapgame',
   startGameClip = 'startgameclip',
   runKodi = 'runkodi',
 }

 export interface EventResponse {
   Action: Actions;
   Parameter: string;
   Version: string;
   System: System;
   Game: Game;
 }

export interface StoragesResponse {
  storages: object;
}

export type Cpu = Record<string, {
  consumption: number[];
}>

export interface Memory {
  total: number;
  free: number[];
  available: number[];
}

export interface Temperature {
  unit: '°C',
  temperatures: number[];
}

export interface MonitoringResponse {
  timestamp: string;
  cpus: Cpu[],
  memory: Memory;
  temperature: Temperature;
}
