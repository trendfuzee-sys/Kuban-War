using System;
using System.IO;
using System.Linq;
using System.Net;
using System.Net.Http;
using System.Text;
using System.Threading;
using System.Threading.Tasks;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.Reflection;
using System.Runtime.InteropServices;
using System.Windows.Forms;
using System.Web.Script.Serialization;
using System.Security.Cryptography;

class Entry { public string path {get;set;} public string asset {get;set;} public string sha256 {get;set;} public long size {get;set;} public long offset {get;set;} }
class Manifest { public string version {get;set;} public string exe {get;set;} public List<Entry> files {get;set;} }
class Asset { public string name {get;set;} public string browser_download_url {get;set;} }
class Release { public string tag_name {get;set;} public string name {get;set;} public string body {get;set;} public string published_at {get;set;} public List<Asset> assets {get;set;} }
class News { public string title {get;set;} public string date {get;set;} public string body {get;set;} }
class Launcher : Form {
 const string Api="https://api.github.com/repos/trendfuzee-sys/Kuban-War";
 const string Raw="https://raw.githubusercontent.com/trendfuzee-sys/Kuban-War/main/news.json";
 static readonly string Data=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"KubanLauncher");
 readonly HttpClient http=new HttpClient(); readonly JavaScriptSerializer json=new JavaScriptSerializer(){MaxJsonLength=16000000};
 readonly Label status=new Label(), folder=new Label(), version=new Label();
 readonly Button play=new Button(), check=new Button(), choose=new Button(), pause=new Button(); readonly CheckBox auto=new CheckBox(){Text="Автоматически скачивать обновления",Width=500,Checked=true};
 readonly System.Media.SoundPlayer soundtrack=new System.Media.SoundPlayer(); readonly CheckBox music=new CheckBox(){Text="Музыка лаунчера",Width=300,Checked=true}; Stream musicResource; Image classicBackground; readonly ProgressBar progress=new ProgressBar(); readonly RichTextBox news=new RichTextBox(), changes=new RichTextBox();
 string root, exeName="Война за Кубань.exe"; Manifest manifest; Release release; List<Entry> pending=new List<Entry>();
 CancellationTokenSource cancel; bool busy, online; Process game;
 [STAThread] static void Main(){Application.EnableVisualStyles();Application.SetCompatibleTextRenderingDefault(false);Application.Run(new Launcher());}
 Launcher(){
  ServicePointManager.SecurityProtocol=SecurityProtocolType.Tls12; ServicePointManager.DefaultConnectionLimit=12; http.DefaultRequestHeaders.UserAgent.ParseAdd("KubanLauncher/2.2.1"); http.Timeout=TimeSpan.FromMinutes(10);
  Directory.CreateDirectory(Data); root=Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.LocalApplicationData),"KubanWarGame");
  string cfg=Path.Combine(Data,"folder.txt"); if(File.Exists(cfg))root=File.ReadAllText(cfg);
  if(File.Exists(Path.Combine(AppDomain.CurrentDomain.BaseDirectory,exeName)) && !File.Exists(cfg))root=AppDomain.CurrentDomain.BaseDirectory;
  Text="Война за Кубань • Launcher 2.2.1";ClientSize=new Size(1100,720);MinimumSize=new Size(940,680);StartPosition=FormStartPosition.CenterScreen;AutoScaleMode=AutoScaleMode.Dpi;BackColor=Color.FromArgb(11,17,26);ForeColor=Color.FromArgb(235,225,205);Font=new Font("Segoe UI",10);
  var assembly=Assembly.GetExecutingAssembly();using(var imageStream=assembly.GetManifestResourceStream("Classic.Background")){if(imageStream!=null)using(var image=Image.FromStream(imageStream))classicBackground=new Bitmap(image);}musicResource=assembly.GetManifestResourceStream("Classic.Music");if(musicResource!=null)soundtrack.Stream=musicResource;
  var canvas=new Panel(){Dock=DockStyle.Fill,BackColor=BackColor};Controls.Add(canvas);
  var header=new Panel(){BackColor=Color.FromArgb(18,26,38)};canvas.Controls.Add(header);
  var title=new Label(){Text="ВОЙНА ЗА КУБАНЬ",Font=new Font("Georgia",23,FontStyle.Bold),ForeColor=Color.FromArgb(228,193,128),BackColor=Color.Transparent,TextAlign=ContentAlignment.MiddleLeft};header.Controls.Add(title);
  var sub=new Label(){Text="KUBAN WAR  /  LAUNCHER 2.2.1",ForeColor=Color.FromArgb(151,161,174),Font=new Font("Segoe UI",9,FontStyle.Bold),TextAlign=ContentAlignment.MiddleLeft};header.Controls.Add(sub);
  var left=new Panel(){BackColor=Color.FromArgb(17,26,39)};var right=new Panel(){BackColor=Color.FromArgb(17,26,39)};canvas.Controls.Add(left);canvas.Controls.Add(right);
  var artwork=new Panel(){BackColor=Color.FromArgb(12,19,30)};left.Controls.Add(artwork);
  artwork.Paint+=(sender,args)=>{var g=args.Graphics;g.InterpolationMode=InterpolationMode.HighQualityBicubic;if(classicBackground!=null){var im=classicBackground;g.DrawImage(im,artwork.ClientRectangle,new Rectangle((int)(im.Width*.025),(int)(im.Height*.10),(int)(im.Width*.43),(int)(im.Height*.75)),GraphicsUnit.Pixel);}using(var pen=new Pen(Color.FromArgb(110,83,47)))g.DrawRectangle(pen,0,0,Math.Max(0,artwork.Width-1),Math.Max(0,artwork.Height-1));};
  var gameLabel=new Label(){Text="ИГРА",Font=new Font("Segoe UI",9,FontStyle.Bold),ForeColor=Color.FromArgb(202,167,105),TextAlign=ContentAlignment.MiddleLeft};left.Controls.Add(gameLabel);
  foreach(var l in new[]{version,status}){l.ForeColor=ForeColor;l.BackColor=left.BackColor;l.TextAlign=ContentAlignment.MiddleLeft;left.Controls.Add(l);}version.Font=new Font("Segoe UI",11,FontStyle.Bold);status.Font=new Font("Segoe UI",9);
  var progressTrack=new Panel(){BackColor=Color.FromArgb(37,49,66)};left.Controls.Add(progressTrack);progressTrack.Paint+=(sender,args)=>{int width=(int)((long)progressTrack.Width*progress.Value/100);using(var brush=new LinearGradientBrush(new Rectangle(0,0,Math.Max(1,progressTrack.Width),Math.Max(1,progressTrack.Height)),Color.FromArgb(145,102,45),Color.FromArgb(231,195,124),0f))args.Graphics.FillRectangle(brush,0,0,width,progressTrack.Height);};
  var progressLabel=new Label(){Text="0%",ForeColor=Color.FromArgb(184,196,210),TextAlign=ContentAlignment.MiddleRight};left.Controls.Add(progressLabel);
  var progressTimer=new System.Windows.Forms.Timer(){Interval=120};progressTimer.Tick+=(sender,args)=>{progressTrack.Invalidate();progressLabel.Text=progress.Value+"%";};progressTimer.Start();FormClosed+=(sender,args)=>progressTimer.Dispose();
  Setup(play,"Скачать игру",left);play.Font=new Font("Segoe UI",15,FontStyle.Bold);play.BackColor=Color.FromArgb(166,119,53);play.ForeColor=Color.FromArgb(255,244,218);
  Setup(check,"Проверить файлы",left);Setup(pause,"Пауза",left);
  Button newsBtn=new Button(), updatesBtn=new Button(), settingsBtn=new Button(), shortcut=new Button();
  foreach(var pair in new[]{new{Button=newsBtn,Text="Новости"},new{Button=updatesBtn,Text="Обновления"},new{Button=settingsBtn,Text="Настройки"}})Setup(pair.Button,pair.Text,right);
  var section=new Label(){Text="НОВОСТИ",Font=new Font("Georgia",19,FontStyle.Bold),ForeColor=Color.FromArgb(228,193,128),TextAlign=ContentAlignment.MiddleLeft};right.Controls.Add(section);
  var rule=new Panel(){BackColor=Color.FromArgb(91,74,51)};right.Controls.Add(rule);
  foreach(var box in new[]{news,changes}){box.ReadOnly=true;box.BackColor=right.BackColor;box.ForeColor=ForeColor;box.BorderStyle=BorderStyle.None;box.Font=new Font("Segoe UI",11);box.DetectUrls=false;right.Controls.Add(box);}
  folder.ForeColor=ForeColor;folder.BackColor=Color.FromArgb(12,19,30);folder.Padding=new Padding(8);folder.TextAlign=ContentAlignment.MiddleLeft;right.Controls.Add(folder);
  Setup(choose,"Изменить папку игры",right);Setup(shortcut,"Создать ярлык на рабочем столе",right);
  var shortcutStatus=new Label(){ForeColor=Color.FromArgb(178,191,205),TextAlign=ContentAlignment.MiddleLeft};right.Controls.Add(shortcutStatus);
  foreach(var cb in new[]{auto,music}){cb.BackColor=right.BackColor;cb.ForeColor=ForeColor;right.Controls.Add(cb);}
  string musicPref=Path.Combine(Data,"music.txt");music.Checked=!File.Exists(musicPref)||File.ReadAllText(musicPref)!="0";music.CheckedChanged+=(a,b)=>{File.WriteAllText(musicPref,music.Checked?"1":"0");SetMusic();};string pref=Path.Combine(Data,"auto.txt");auto.Checked=!File.Exists(pref)||File.ReadAllText(pref)!="0";auto.CheckedChanged+=(a,b)=>File.WriteAllText(pref,auto.Checked?"1":"0");
  shortcut.Click+=(sender,args)=>{try{CreateDesktopShortcut();shortcutStatus.Text="Ярлык создан: Война за Кубань.lnk";shortcutStatus.ForeColor=Color.FromArgb(133,198,150);}catch(Exception ex){shortcutStatus.Text="Не удалось создать ярлык: "+ex.Message;shortcutStatus.ForeColor=Color.FromArgb(241,155,136);}};
  Action<int> showPage=page=>{news.Visible=page==0;changes.Visible=page==1;folder.Visible=choose.Visible=auto.Visible=music.Visible=shortcut.Visible=shortcutStatus.Visible=page==2;section.Text=new[]{"Новости игры","Обновления","Настройки"}[page];var nav=new[]{newsBtn,updatesBtn,settingsBtn};for(int i=0;i<nav.Length;i++){nav[i].BackColor=i==page?Color.FromArgb(96,72,41):Color.FromArgb(27,39,55);nav[i].FlatAppearance.BorderColor=i==page?Color.FromArgb(194,152,82):Color.FromArgb(55,69,87);}};
  newsBtn.Click+=(a,b)=>showPage(0);updatesBtn.Click+=(a,b)=>showPage(1);settingsBtn.Click+=(a,b)=>showPage(2);
  Action layout=()=>{int w=canvas.ClientSize.Width,h=canvas.ClientSize.Height;int pad=20,headerHeight=84,bodyHeight=Math.Max(1,h-headerHeight-2*pad),leftWidth=(int)((w-3*pad)*.40),rightWidth=w-3*pad-leftWidth;header.SetBounds(0,0,w,headerHeight);title.SetBounds(24,8,w-48,39);sub.SetBounds(26,48,w-52,22);left.SetBounds(pad,headerHeight+pad,leftWidth,bodyHeight);right.SetBounds(2*pad+leftWidth,headerHeight+pad,rightWidth,bodyHeight);
    int inset=16,lw=leftWidth-2*inset,rw=rightWidth-2*inset,artHeight=Math.Max(100,bodyHeight-232);artwork.SetBounds(inset,inset,lw,artHeight);artwork.Invalidate();int y=artHeight+inset+8;
    gameLabel.SetBounds(inset,y,lw,20);version.SetBounds(inset,y+22,lw,25);status.SetBounds(inset,y+48,lw,38);progressTrack.SetBounds(inset,y+90,Math.Max(1,lw-48),8);progressLabel.SetBounds(inset+lw-44,y+81,44,26);play.SetBounds(inset,y+109,lw,47);check.SetBounds(inset,y+164,(lw-8)/2,34);pause.SetBounds(inset+(lw-8)/2+8,y+164,lw-(lw-8)/2-8,34);
    int navWidth=(rw-16)/3;newsBtn.SetBounds(inset,16,navWidth,38);updatesBtn.SetBounds(inset+navWidth+8,16,navWidth,38);settingsBtn.SetBounds(inset+2*(navWidth+8),16,rw-2*(navWidth+8),38);section.SetBounds(inset,72,rw,38);rule.SetBounds(inset,117,rw,1);news.SetBounds(inset,132,rw,Math.Max(1,bodyHeight-148));changes.Bounds=news.Bounds;folder.SetBounds(inset,136,rw,65);choose.SetBounds(inset,211,rw,42);auto.SetBounds(inset,267,rw,34);music.SetBounds(inset,308,rw,34);shortcut.SetBounds(inset,360,rw,44);shortcutStatus.SetBounds(inset,412,rw,55);
  };canvas.Resize+=(a,b)=>layout();layout();showPage(0);
  choose.Click+=async (a,b)=>{using(var d=new FolderBrowserDialog()){d.Description="Выберите папку с EXE или пустую папку для установки";if(d.ShowDialog()!=DialogResult.OK)return;root=d.SelectedPath;File.WriteAllText(cfg,root);await RefreshGame();}};
  check.Click+=async(a,b)=>await RefreshGame();pause.Click+=(a,b)=>{if(cancel!=null)cancel.Cancel();};play.Click+=async(a,b)=>{if(online && pending.Count>0)await Install();else if(File.Exists(GameExe())){try{game=Process.Start(new ProcessStartInfo(GameExe()){WorkingDirectory=root});}catch(Exception e){status.Text=e.Message;}}else await RefreshGame();};
  Shown+=async(a,b)=>{SetMusic();await RefreshGame();if(auto.Checked && online && pending.Count>0 && File.Exists(GameExe()) && !Running())await Install();};FormClosing+=(a,b)=>{if(busy){b.Cancel=true;status.Text="Сначала завершите или приостановите операцию.";if(cancel!=null)cancel.Cancel();}};
  FormClosed+=(a,b)=>{soundtrack.Stop();soundtrack.Dispose();if(musicResource!=null)musicResource.Dispose();if(classicBackground!=null)classicBackground.Dispose();http.Dispose();};news.Text="Новости пока не загружены."; changes.Text="Обновления пока не загружены.";UpdateUI();
 }
 void SetMusic(){try{if(music.Checked&&musicResource!=null)soundtrack.PlayLooping();else soundtrack.Stop();}catch(Exception e){Debug.WriteLine(e.Message);}}
 void CreateDesktopShortcut(){string desktop=Environment.GetFolderPath(Environment.SpecialFolder.DesktopDirectory);if(String.IsNullOrEmpty(desktop))throw new IOException("Рабочий стол не найден");string launcherPath=Application.ExecutablePath;string shortcutPath=Path.Combine(desktop,"Война за Кубань.lnk");Type shellType=Type.GetTypeFromProgID("WScript.Shell");if(shellType==null)throw new InvalidOperationException("Windows Shell недоступен");object shell=Activator.CreateInstance(shellType),link=null;try{link=shellType.InvokeMember("CreateShortcut",BindingFlags.InvokeMethod,null,shell,new object[]{shortcutPath});Type lt=link.GetType();lt.InvokeMember("TargetPath",BindingFlags.SetProperty,null,link,new object[]{launcherPath});lt.InvokeMember("WorkingDirectory",BindingFlags.SetProperty,null,link,new object[]{Path.GetDirectoryName(launcherPath)});lt.InvokeMember("Description",BindingFlags.SetProperty,null,link,new object[]{"Война за Кубань — запуск и обновления"});lt.InvokeMember("IconLocation",BindingFlags.SetProperty,null,link,new object[]{(File.Exists(GameExe())?GameExe():launcherPath)+",0"});lt.InvokeMember("Save",BindingFlags.InvokeMethod,null,link,null);}finally{if(link!=null&&Marshal.IsComObject(link))Marshal.FinalReleaseComObject(link);if(Marshal.IsComObject(shell))Marshal.FinalReleaseComObject(shell);}}
 void Setup(Button b,string t,Control p){b.Text=t;b.Width=300;b.Height=43;b.FlatStyle=FlatStyle.Flat;b.BackColor=Color.FromArgb(29,42,58);b.ForeColor=Color.FromArgb(236,226,207);b.Font=new Font("Segoe UI",10,FontStyle.Bold);b.Cursor=Cursors.Hand;b.UseVisualStyleBackColor=false;b.FlatAppearance.BorderColor=Color.FromArgb(75,88,103);b.FlatAppearance.MouseOverBackColor=Color.FromArgb(89,70,43);b.FlatAppearance.MouseDownBackColor=Color.FromArgb(61,49,32);p.Controls.Add(b);}
 string GameExe(){return Path.Combine(root,exeName);}
 void UpdateUI(){folder.Text=root;choose.Enabled=check.Enabled=!busy;pause.Enabled=busy && cancel!=null;play.Enabled=!busy;play.Text=busy?(cancel!=null?"Загрузка…":"Проверка…"):online&&pending.Count>0?(File.Exists(GameExe())?"Обновить / восстановить":"Скачать игру"):"Играть";if(!busy&&!online&&!File.Exists(GameExe()))play.Text="Повторить проверку";}
 static string Safe(string basePath,string relative){
  if(String.IsNullOrWhiteSpace(relative)||relative.Contains(":")||relative.Contains("\\")||relative.StartsWith("/")||relative.Split('/').Any(p=>p==""||p=="."||p==".."||p.EndsWith(".")||p.EndsWith(" ")))throw new Exception("Недопустимый путь");
  string b=Path.GetFullPath(basePath).TrimEnd(Path.DirectorySeparatorChar)+Path.DirectorySeparatorChar;string pth=Path.GetFullPath(Path.Combine(b,relative.Replace('/',Path.DirectorySeparatorChar)));
  if(!pth.StartsWith(b,StringComparison.OrdinalIgnoreCase))throw new Exception("Путь вне игры");
  for(string p=pth; p!=null && p.Length>=b.Length-1; p=Path.GetDirectoryName(p)){if((File.Exists(p)||Directory.Exists(p))&&(File.GetAttributes(p)&FileAttributes.ReparsePoint)!=0)throw new Exception("Символьная ссылка запрещена");if(p.Length==b.Length-1)break;}
  return pth;
 }
 static string Hash(string path){using(var f=File.OpenRead(path))using(var h=SHA256.Create())return BitConverter.ToString(h.ComputeHash(f)).Replace("-","").ToLowerInvariant();}
 static bool Valid(string p,Entry e){return File.Exists(p)&&new FileInfo(p).Length==e.size&&Hash(p)==e.sha256;}
 string AssetUrl(string name){var a=release.assets.Single(x=>x.name==name);var uri=new Uri(a.browser_download_url);if(uri.Scheme!="https"||uri.Host!="github.com"||!uri.AbsolutePath.StartsWith("/trendfuzee-sys/Kuban-War/releases/download/",StringComparison.Ordinal))throw new Exception("Недоверенный адрес");return a.browser_download_url;}
 async Task RefreshGame(){
  busy=true;online=false;pending.Clear();UpdateUI();status.Text="Проверка обновлений…";version.Text="Проверка версии";progress.Value=0;
  try {
   try{var feed=json.Deserialize<List<News>>(await http.GetStringAsync(Raw));news.Text=String.Join("\n\n",feed.Select(x=>x.date+"  "+x.title+"\n"+x.body));File.WriteAllText(Path.Combine(Data,"news.txt"),news.Text);}catch{if(File.Exists(Path.Combine(Data,"news.txt")))news.Text=File.ReadAllText(Path.Combine(Data,"news.txt"));}
   release=json.Deserialize<Release>(await http.GetStringAsync(Api+"/releases/latest"));
   changes.Text=release.name+" • "+release.published_at+"\n\n"+release.body;
   manifest=json.Deserialize<Manifest>(await http.GetStringAsync(AssetUrl("manifest.json")));
   if(manifest.files==null||manifest.files.Count==0||manifest.files.Count>10000||!System.Text.RegularExpressions.Regex.IsMatch(manifest.version??"",@"^[0-9]+\.[0-9]+\.[0-9]+$"))throw new Exception("Некорректный манифест");
   if(String.IsNullOrEmpty(manifest.exe)||manifest.exe.Contains("/")||!manifest.exe.EndsWith(".exe",StringComparison.OrdinalIgnoreCase)||!manifest.files.Any(x=>x.path==manifest.exe))throw new Exception("EXE отсутствует в манифесте");
   exeName=manifest.exe;var seen=new HashSet<string>(StringComparer.OrdinalIgnoreCase);
   foreach(var e in manifest.files){Safe(root,e.path);if(!seen.Add(e.path)||e.size<0||e.offset<0||e.offset>long.MaxValue-e.size||!System.Text.RegularExpressions.Regex.IsMatch(e.sha256??"","^[a-f0-9]{64}$"))throw new Exception("Некорректная запись манифеста");AssetUrl(e.asset);}
   pending=await Task.Run(()=>manifest.files.Where(e=>!Valid(Safe(root,e.path),e)).ToList());
   online=true;version.Text=(pending.Count==0?"Установленная версия: ":"Доступная версия: ")+manifest.version;status.Text=pending.Count==0?"Игра актуальна.":String.Format("К загрузке: {0} файлов • {1:F1} МБ",pending.Count,pending.Sum(e=>e.size)/1048576.0);
  }catch(Exception e){status.Text="Обновления недоступны: "+e.Message;version.Text=File.Exists(GameExe())?"Офлайн • установленная игра":"Нет опубликованной сборки";}
  finally{busy=false;UpdateUI();}
 }
 bool Running(){if(game!=null&&!game.HasExited)return true;return Process.GetProcessesByName(Path.GetFileNameWithoutExtension(exeName)).Length>0;}
 async Task Install(){
  if(Running()){status.Text="Закройте игру перед обновлением.";return;}
  busy=true;cancel=new CancellationTokenSource();UpdateUI();var ct=cancel.Token;
  string stage=Path.Combine(Data,"stage",manifest.version), backup=Path.Combine(Data,"backup",Guid.NewGuid().ToString("N"));bool success=false;
  try{
   Directory.CreateDirectory(root);Directory.CreateDirectory(stage);
   var jobs=pending.OrderByDescending(e=>e.size).ToArray();
   long total=jobs.Sum(e=>e.size),done=0,networkBytes=0;int completed=0,nextJob=-1;
   var watch=Stopwatch.StartNew();
   using(var group=CancellationTokenSource.CreateLinkedTokenSource(ct))
   using(var meter=new System.Windows.Forms.Timer(){Interval=200}){
    var token=group.Token;
    meter.Tick+=(sender,args)=>{long bytes=Interlocked.Read(ref done),received=Interlocked.Read(ref networkBytes);progress.Value=(int)Math.Min(99,bytes*100.0/Math.Max(1,total));status.Text=String.Format("{0}/{1} файлов • {2:F1}/{3:F1} МБ • {4:F1} МБ/с",Volatile.Read(ref completed),jobs.Length,bytes/1048576.0,total/1048576.0,received/1048576.0/Math.Max(1,watch.Elapsed.TotalSeconds));};
    meter.Start();
    var workers=Enumerable.Range(0,Math.Min(6,jobs.Length)).Select(worker=>Task.Run(async ()=>{
      try{
       while(true){
        token.ThrowIfCancellationRequested();int index=Interlocked.Increment(ref nextJob);if(index>=jobs.Length)return;
        var e=jobs[index];string p=Safe(stage,e.path);Directory.CreateDirectory(Path.GetDirectoryName(p));
        if(Valid(p,e)){Interlocked.Add(ref done,e.size);Interlocked.Increment(ref completed);continue;}
        string tmp=p+".part";
        for(int attempt=0;;attempt++){
         long current=0;
         try{
          token.ThrowIfCancellationRequested();
          if(e.size==0)File.WriteAllBytes(tmp,new byte[0]);
          else using(var request=new HttpRequestMessage(HttpMethod.Get,AssetUrl(e.asset))){
           if(e.asset=="files.pack")request.Headers.Range=new System.Net.Http.Headers.RangeHeaderValue(e.offset,e.offset+e.size-1);
           using(var response=await http.SendAsync(request,HttpCompletionOption.ResponseHeadersRead,token).ConfigureAwait(false)){
            response.EnsureSuccessStatusCode();
            if(e.asset=="files.pack"&&(response.StatusCode!=HttpStatusCode.PartialContent||response.Content.Headers.ContentRange==null||response.Content.Headers.ContentRange.From!=e.offset||response.Content.Headers.ContentRange.To!=e.offset+e.size-1))throw new IOException("Сервер не поддерживает частичную загрузку файлов");
            using(var input=await response.Content.ReadAsStreamAsync().ConfigureAwait(false))
            using(var output=new FileStream(tmp,FileMode.Create,FileAccess.Write,FileShare.None,262144,true)){
             byte[] buffer=new byte[262144];int count;
             while((count=await input.ReadAsync(buffer,0,buffer.Length,token).ConfigureAwait(false))>0){
              if(count>e.size-current)throw new IOException("Размер превышен");
              await output.WriteAsync(buffer,0,count,token).ConfigureAwait(false);current+=count;Interlocked.Add(ref done,count);Interlocked.Add(ref networkBytes,count);
             }
            }
           }
          }
          if(!Valid(tmp,e))throw new IOException("Ошибка контрольной суммы: "+e.path);
          if(File.Exists(p))File.Delete(p);File.Move(tmp,p);Interlocked.Increment(ref completed);break;
         }catch(Exception){Interlocked.Add(ref done,-current);if(File.Exists(tmp))File.Delete(tmp);if(token.IsCancellationRequested||attempt>=2)throw;await Task.Delay(500*(attempt+1),token).ConfigureAwait(false);}
        }
       }
      }catch{group.Cancel();throw;}
    },token)).ToArray();
    try{await Task.WhenAll(workers);}finally{meter.Stop();}
   }
   status.Text="Установка проверенных файлов…";
   ct.ThrowIfCancellationRequested();if(Running())throw new Exception("Игра запущена");pause.Enabled=false;
   await Task.Run(()=>{var applied=new List<Entry>();try{foreach(var e in pending){string dest=Safe(root,e.path),old=Safe(backup,e.path);Directory.CreateDirectory(Path.GetDirectoryName(dest));if(File.Exists(dest)){Directory.CreateDirectory(Path.GetDirectoryName(old));File.Copy(dest,old,true);}applied.Add(e);File.Copy(Safe(stage,e.path),dest,true);if(!Valid(dest,e))throw new Exception("Ошибка установки");}}catch{foreach(var e in applied.AsEnumerable().Reverse()){string dest=Safe(root,e.path),old=Safe(backup,e.path);if(File.Exists(old))File.Copy(old,dest,true);else if(File.Exists(dest))File.Delete(dest);}throw;}});
   success=true;progress.Value=100;status.Text="Установка завершена.";pending.Clear();
  }catch(OperationCanceledException){status.Text="Приостановлено. Готовые файлы сохранены; нажмите обновить для продолжения.";}catch(Exception e){status.Text="Ошибка: "+e.Message;}
  finally{cancel.Dispose();cancel=null;busy=false;UpdateUI();}
  if(success)await RefreshGame();
 }
}
