import 'package:flutter/material.dart';
import 'package:firebase_core/firebase_core.dart';
import 'package:firebase_database/firebase_database.dart';
import 'firebase_options.dart';

void main() async {
  WidgetsFlutterBinding.ensureInitialized();
  await Firebase.initializeApp(options: DefaultFirebaseOptions.currentPlatform);
  runApp(const MyApp());
}

class MyApp extends StatelessWidget {
  const MyApp({super.key});

  @override
  Widget build(BuildContext context) {
    return const MaterialApp(
      debugShowCheckedModeBanner: false,
      home: RealtimePage(),
    );
  }
}

class RealtimePage extends StatefulWidget {
  const RealtimePage({super.key});

  @override
  State<RealtimePage> createState() => _RealtimePageState();
}

class _RealtimePageState extends State<RealtimePage> {
  final db = FirebaseDatabase.instance.ref("sensor");

  double distance = 0;
  bool lidOpen = false;

  @override
  void initState() {
    super.initState();

    db.child("distance").onValue.listen((event) {
      final val = event.snapshot.value;
      if (val != null) {
        setState(() => distance = (val as num).toDouble());
      }
    });

    db.child("lidOpen").onValue.listen((event) {
      final val = event.snapshot.value;
      if (val != null) {
        setState(() => lidOpen = val as bool);
      }
    });
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: AppBar(title: const Text("Smart Bin Monitor")),
      body: Center(
        child: Column(
          mainAxisAlignment: MainAxisAlignment.center,
          children: [
            Text(
              "Distance",
              style: TextStyle(fontSize: 22, color: Colors.grey[700]),
            ),
            Text(
              "${distance.toStringAsFixed(1)} cm",
              style: const TextStyle(fontSize: 40, fontWeight: FontWeight.bold),
            ),
            const SizedBox(height: 40),
            Text(
              "Servo Status",
              style: TextStyle(fontSize: 22, color: Colors.grey[700]),
            ),
            Text(
              lidOpen ? "OPEN" : "CLOSE",
              style: TextStyle(
                fontSize: 40,
                fontWeight: FontWeight.bold,
                color: lidOpen ? Colors.green : Colors.red,
              ),
            ),
          ],
        ),
      ),
    );
  }
}
