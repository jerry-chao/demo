// This is a basic Flutter widget test.
//
// To perform an interaction with a widget in your test, use the WidgetTester
// utility in the flutter_test package. For example, you can send tap and scroll
// gestures. You can also use WidgetTester to find child widgets in the widget
// tree, read text, and verify that the values of widget properties are correct.

import 'package:flutter/material.dart';
import 'package:flutter_test/flutter_test.dart';

import 'package:demo/main.dart';

void main() {
  testWidgets('Car Manager app loads correctly', (WidgetTester tester) async {
    // Build our app and trigger a frame.
    await tester.pumpWidget(const CarManagerApp());

    // Verify that the app loads with correct title
    expect(find.text('Car Manager'), findsOneWidget);
    expect(find.text('Welcome to Car Manager'), findsOneWidget);

    // Verify that basic navigation elements are present
    expect(find.byType(FloatingActionButton), findsOneWidget);
  });
}
